#include "../headers/kernel_conexiones.h"

void iniciar_conexiones(){
    iniciar_servidor_en_hilo(PUERTO_ESCUCHA_IO, kernel_log, "IO", manejar_cliente_io);
    iniciar_servidor_en_hilo(PUERTO_ESCUCHA_DISPATCH, kernel_log, "CPU_DISPATCH", manejar_cliente_cpu_dispatch);
    iniciar_servidor_en_hilo(PUERTO_ESCUCHA_INTERRUPT, kernel_log, "CPU_INTERRUPT", manejar_cliente_cpu_interrupt);
    // int fd_memoria = conectar_a_memoria();
    /******** SOLO ES PARA PROBAR LA SOLICITUD DE IO **************/
    // bool control = true; 
    // while (control){
    //     if(!lista_io == NULL){
    //         if(!list_is_empty(lista_io)){
    //             int* fd_io = list_get(lista_io,0);
    //             enviar_solicitud_io(1,7000000,*fd_io);
    //             control = false;
    //         }
    //     }
    // }
    sleep(200000); // Solo para probar y no se termine el programa.
}

/**********************IO******************************/
void* manejar_cliente_io(void* arg) {
    int* fd = (int*)arg;
    log_debug(kernel_log,"Atendiendo cliente fd[%d]", *fd);
    char* nombre = recibir_handshake_id(*fd, HANDSHAKE_IO_KERNEL,kernel_log,"IO"); 
    if(nombre != NULL){
        log_debug(kernel_log,"IO-%s conectado en el fd:%d.",nombre,*fd);
        t_io* io = crear_io(nombre,*fd);
        free(fd);
        atender_io(io); 
    };
    free(fd);
    return NULL;
}

void atender_io(t_io* io){
    buscar_proceso_bloqueado(io);
    while(1){
        int cop_op = recibir_operacion(io->fd);
        switch (cop_op){
            case FINALIZACION_IO:
                log_debug(kernel_log,"Ha sido finalizada la IO solicita al fd: %d",io->fd);
                uint32_t pid = recibir_finalizacion_io(io->fd);
                if(verificar_finalizacion_io(pid,io)){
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
    t_pcb* proceso_que_termino = io->proceso_actual;
    io->proceso_actual = NULL;
    io->libre = true;
    pthread_mutex_unlock(&mutex_ios);
    
    remover_proceso_blocked_io(proceso_que_termino);

    agregar_proceso_a_ready(proceso_que_termino);

    log_info(kernel_log, "IO %s se libera. Proceso %d finalizó su uso.", io->nombre, proceso_que_termino->pid);

    // Buscar en la cola de bloqueados un proceso esperando por esta IO
    buscar_proceso_bloqueado(io);

}

void buscar_proceso_bloqueado(t_io* io){
    pthread_mutex_lock(&mutex_ios);
    for (int i = 0; i < list_size(cola_blocked_io); i++) {
        bloqueado_io* bloqueado = list_get(cola_blocked_io, i);
        if (strcmp(bloqueado->nombre_io, io->nombre) == 0) {
            io->estado = OCUPADO;
            io->proceso_actual = bloqueado->proceso;
            enviar_solicitud_io(bloqueado->proceso->pid,bloqueado->tiempo,io->fd);
        }
    }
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
    // Eliminar la IO del diccionario
    t_list* lista_io = dictionary_get(IOs,io->nombre);
    list_remove_element(lista_io, io);
    free(io->nombre);
    free(io);

    pthread_mutex_unlock(&mutex_ios);
}



/****************************** CPU *********************************/
void* manejar_cliente_cpu_dispatch(void* arg) {
    int* fd = (int*)arg;
    log_debug(kernel_log, "Atendiendo cliente CPU_DISPATCH fd[%d]", *fd);

    char* identificador = recibir_handshake_id(*fd, HANDSHAKE_CPU_KERNEL_DISPATCH, kernel_log,"CPU-DISPATCH");

    if (identificador != NULL) {
        log_debug(kernel_log, "CPU_DISPATCH identificada como: %s", identificador);

        // Guardar el fd en alguna estructura si hace falta
        // dictionary_put(cpu_dispatch, identificador, fd);

        atender_cpu_dispatch(*fd, identificador);
        free(identificador);
    }

    free(fd);
    return NULL;
}



void atender_cpu_dispatch(int fd_cliente, char* id_cpu) {
    while (1) {
        int cop_op = recibir_operacion(fd_cliente);
        switch (cop_op) {
            case IO:
                //recibir_syscall_IO(); Recibir parametro PID - DISPOSITIVO_IO - Tiempo
                log_info(kernel_log,"## (<PID>) - Bloqueado por IO: <DISPOSITIVO_IO>");
                // fd_io = buscar_io_libre(dispositivo_io)
                //enviar_solicitud_io(pid,tiempo,fd_io)
            case ERROR:
                log_error(kernel_log, "Desconexión de CPU_DISPATCH [%s]", id_cpu);
                return; 
            default:
                log_warning(kernel_log, "Código desconocido por dispatch [%s]: %d", id_cpu, cop_op);
                break;
        }
    }
}

void* manejar_cliente_cpu_interrupt(void* arg) {
    int* fd = (int*)arg;
    log_debug(kernel_log, "Atendiendo cliente CPU_INTERRUPT fd[%d]", *fd);

    char* identificador = recibir_handshake_id(*fd, HANDSHAKE_CPU_KERNEL_INTERRUPT, kernel_log,"CPU-INTERRUPT");

    if (identificador != NULL) {
        log_debug(kernel_log, "CPU_INTERRUPT identificada como: %s", identificador);

        // Guardar el fd si querés
        // dictionary_put(cpu_interrupt, identificador, fd);

        atender_cpu_interrupt(*fd, identificador);
        free(identificador);
    }

    free(fd);
    return NULL;
}

void atender_cpu_interrupt(int fd_cliente, char* id_cpu) {

    while (1) {
        int cop_op = recibir_operacion(fd_cliente);
        switch (cop_op) {
            // case INTERRUPCION: Ejemplo.
            //     log_info(kernel_log, "CPU_INTERRUPT [%s] recibió señal de interrupción", id_cpu);
            //     // manejar interrupcion
            //     break;
            case ERROR:
                log_error(kernel_log, "Desconexión de CPU_INTERRUPT [%s]", id_cpu);
                return;
            default:
                log_warning(kernel_log, "Código desconocido por interrupt [%s]: %d", id_cpu, cop_op);
                break;
        }
    }
}

/**************************** CONEXION A MEMORIA **********************************/

// Conexion a memoria - EFIMERA

int conectar_a_memoria(){ 
    int fd_memoria = crear_conexion(IP_MEMORIA,PUERTO_MEMORIA,kernel_log);
    if(fd_memoria >= 0){
        if(realizar_handshake(fd_memoria,HANDSHAKE_KERNEL_MEMORIA,kernel_log,"Memoria")){
            return fd_memoria;
            }
        }
    return -1;
}








