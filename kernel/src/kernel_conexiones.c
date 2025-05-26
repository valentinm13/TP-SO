#include "../headers/kernel_conexiones.h"

void iniciar_conexiones(){
    iniciar_servidor_en_hilo(PUERTO_ESCUCHA_IO, kernel_log, "IO", manejar_cliente_io);
    iniciar_servidor_en_hilo(PUERTO_ESCUCHA_DISPATCH, kernel_log, "CPU_DISPATCH", manejar_cliente_cpu_dispatch);
    iniciar_servidor_en_hilo(PUERTO_ESCUCHA_INTERRUPT, kernel_log, "CPU_INTERRUPT", manejar_cliente_cpu_interrupt);
}

/**********************IO******************************/
void* manejar_cliente_io(void* arg) {
    int fd = *(int*)arg;
    free(arg);
    log_debug(kernel_log,"Atendiendo cliente fd[%d]", fd);
    char* nombre = recibir_handshake_id(fd, HANDSHAKE_IO_KERNEL,kernel_log,"IO"); 
    if(nombre != NULL){
        log_debug(kernel_log,"IO-%s conectado en el fd:%d.",nombre,fd);
        t_io* io = registrar_io(nombre,fd);
        atender_io(io); 
    }
    else{
        free(nombre);
    }
    return NULL;
}

void atender_io(t_io* io){
    buscar_proceso_bloqueado(io); // Cada vez que se conecta una nueva IO se busca si hay algun proceso bloqueado esperando por esa IO.
    while(1){
        int cop_op = recibir_operacion(io->fd);
        switch (cop_op){
            case FINALIZACION_IO:
                log_debug(kernel_log,"Ha sido finalizada la IO solicita al fd: %d",io->fd);
                uint32_t pid = recibir_finalizacion_io(io->fd);
                if(verificar_finalizacion_io(pid, io)){
                    finalizar_uso_io(io);
                }
                break;
            case ERROR:
                log_error(kernel_log,"La IO[%s] con fd[%d] se ha desconectado ....",io->nombre,io->fd);
                desconectar_io(io);
                return;
            default:
                log_warning(kernel_log,"Operacion desconocida.Enviada por el fd: %d",io->fd);
                break;
        }
    }
}

bool verificar_finalizacion_io(uint32_t pid,t_io* io){
    if(pid == io->proceso_actual->pid){
        return true;
    }
    log_error(kernel_log,"La finalizacion de la IO con PID <%d> no corresponde con el PID <%d> que se tenia configurado",pid,io->proceso_actual->pid);
    return false;
}

void finalizar_uso_io(t_io* io) {
    pthread_mutex_lock(&mutex_ios);
    // Liberar la IO actual
    t_pcb* proceso_finalizado = io->proceso_actual;
    io->proceso_actual = NULL;
    io->estado = LIBRE;
    pthread_mutex_unlock(&mutex_ios);
    remover_proceso_blocked_io(proceso_finalizado);
    agregar_proceso_a_ready(proceso_finalizado);
    log_trace(kernel_log, "IO %s se libera. Proceso %d finalizó su uso.", io->nombre, proceso_finalizado->pid);

    // Buscar en la cola de bloqueados un proceso esperando por esta IO
    buscar_proceso_bloqueado(io);
}

void buscar_proceso_bloqueado(t_io* io){
    pthread_mutex_lock(&mutex_ios);
    pthread_mutex_lock(&mutex_cola_blocked_io);
    for (int i = 0; i < list_size(cola_blocked_io); i++) {
        bloqueado_io* bloqueado = list_get(cola_blocked_io, i);
        log_trace(kernel_log,"BLOQUEADO_IO :%p - PROCESO: %d - NOMBRE_IO:%s ",bloqueado,bloqueado->proceso->pid,bloqueado->nombre_io);
        if (strcmp(bloqueado->nombre_io, io->nombre) == 0  && bloqueado->estado == LIBRE) {
            bloqueado->estado = OCUPADO;
            pthread_mutex_unlock(&mutex_cola_blocked_io);
            io->estado = OCUPADO;
            io->proceso_actual = bloqueado->proceso;
            log_debug(kernel_log, "IO %s [%d] se ocupa. Se encontro proceso[%d] en la cola blocked io.", io->nombre,io->fd,bloqueado->proceso->pid);
            enviar_solicitud_io(bloqueado->proceso->pid,bloqueado->tiempo,io->fd);
            pthread_mutex_unlock(&mutex_ios);
            return;
        }
    }
    pthread_mutex_unlock(&mutex_cola_blocked_io);
    log_debug(kernel_log, "IO %s [%d] queda libre. No se encontro ningun proceso en la cola blocked io.", io->nombre,io->fd);
    pthread_mutex_unlock(&mutex_ios);
}

void desconectar_io(t_io* io){
    log_warning(kernel_log, "Se desconecta la IO %s", io->nombre);
    // Si estaba ejecutando un proceso, se termina
    if (io->proceso_actual != NULL) {
        t_pcb* proceso = io->proceso_actual;
        log_warning(kernel_log, "IO %s se desconectó mientras era usada por el proceso %d. Proceso finaliza.", io->nombre, proceso->pid);
        remover_proceso_blocked_io(io->proceso_actual);
        syscall_EXIT(io->proceso_actual);
    }
    pthread_mutex_lock(&mutex_ios);
    remover_io(io); // Eliminar la IO del diccionario
    pthread_mutex_unlock(&mutex_ios);
}

/****************************** CPU *********************************/

void* manejar_cliente_cpu_dispatch(void* arg) {
    int fd = *(int*)arg;
    free(arg);
    log_debug(kernel_log, "Atendiendo cliente CPU_DISPATCH fd[%d]", fd);
    char* id = recibir_handshake_id(fd, HANDSHAKE_CPU_KERNEL_DISPATCH, kernel_log,"CPU-DISPATCH");
    if (id != NULL) {
        t_cpu* cpu = registar_cpu(id, fd, true);
        atender_cpu_dispatch(cpu);
    }
    else{
        free(id);
    }
    return NULL;
}

void atender_cpu_dispatch(t_cpu* cpu) {
    while (1) {
        int cop_op = recibir_operacion(cpu->fd_dispatch);
        switch (cop_op) {
            case FINALIZACION_CPU:
                log_info(kernel_log, "EXIT de cpu %s", cpu->id);
                finalizacion_cpu* finalizacion = recibir_finalizacion_cpu(cpu->fd_dispatch);
                cpu->estado = LIBRE;
                free(finalizacion);
                break;
            case ERROR:
                log_error(kernel_log, "Desconexión de CPU_DISPATCH [%s]", cpu->id);
                return; 
            default:
                log_warning(kernel_log, "Código desconocido por dispatch [%s]: %d",cpu->id, cop_op);
                break;
        }
    }
}

void* manejar_cliente_cpu_interrupt(void* arg) {
    int fd = *(int*)arg;
    free(arg);
    log_debug(kernel_log, "Atendiendo cliente CPU_INTERRUPT fd[%d]", fd);
    char* id = recibir_handshake_id(fd, HANDSHAKE_CPU_KERNEL_INTERRUPT, kernel_log,"CPU-INTERRUPT");
    if (id!= NULL) {
        t_cpu* cpu = registar_cpu(id, fd, false);
        atender_cpu_interrupt(cpu);
    }
    else{
        free(id);
    }
    return NULL;
}

void atender_cpu_interrupt(t_cpu* cpu) {
    while (1) {
        int cop_op = recibir_operacion(cpu->fd_interrupt);
        switch (cop_op) {
            case ERROR:
                log_error(kernel_log, "Desconexión de CPU_INTERRUPT [%s]", cpu->id);
                return;
            default:
                log_warning(kernel_log, "Código desconocido por interrupt [%s]: %d",cpu->id, cop_op);
                break;
        }
    }
}

bool enviar_proceso_a_memoria(t_pcb* p){
    int fd_memoria = conectar_a_memoria();
    if(fd_memoria == -1) {
        log_error(kernel_log, "No se pudo conectar a memoria para enviar el proceso %d", p->pid);
        return false;
    }

    t_paquete* paquete = crear_solicitud_proceso_memoria(p->pid, p->tamanio, p->path_archivo);
    enviar_paquete(paquete, fd_memoria);

    if(recibir_respuesta_ok(fd_memoria)) {
        log_info(kernel_log, "Se pudo agregar a memoria el proceso con pid %d", p->pid);
        liberar_conexion(fd_memoria);
        return true;
    }
    else {
        log_info(kernel_log, "No se pudo agregar a memoria el proceso con pid %d", p->pid);
        liberar_conexion(fd_memoria);
        return false;
    }
}

bool solicitar_eliminar_memoria(t_pcb* proceso){
    int fd_memoria = conectar_a_memoria();
    if(fd_memoria == -1) {
        log_error(kernel_log, "No se pudo conectar a memoria para finalizar el proceso %d", proceso->pid);
        return false;
    }
    
    t_paquete* paquete = crear_solicitud_finalizar_proceso_memoria(proceso->pid);
    enviar_paquete(paquete, fd_memoria);
    if(recibir_respuesta_ok(fd_memoria)) {
        log_info(kernel_log, "Se pudo finalizar el proceso con pid %d", proceso->pid);
        liberar_conexion(fd_memoria);
        return true;
    }

    log_error(kernel_log, "No se pudo finalizar el proceso con pid %d", proceso->pid);
    liberar_conexion(fd_memoria);
    return false;
}