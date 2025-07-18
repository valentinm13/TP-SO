#include "../headers/conexion_io.h"


void iniciar_conexion_io(){
    iniciar_servidor_en_hilo(PUERTO_ESCUCHA_IO, kernel_log, "IO",manejar_cliente_io,true);
}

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
    pthread_mutex_lock(&mutex_cola_blocked_io);
    t_pcb* proceso_finalizado = io->proceso_actual;
    liberar_io(io);
    log_trace(kernel_log, "IO %s se libera. Proceso %d finalizó su uso.", io->nombre, proceso_finalizado->pid);
    log_info(kernel_log, "## (%d) finalizó IO y pasa a READY.", proceso_finalizado->pid);
    liberar_io(io);
    remover_proceso_blocked_io(proceso_finalizado);
    cambiar_proceso_a_ready_correspondiente(proceso_finalizado);
    liberar_io(io);
    buscar_proceso_bloqueado(io);
    pthread_mutex_unlock(&mutex_cola_blocked_io);
    pthread_mutex_unlock(&mutex_ios);
}

void buscar_proceso_bloqueado(t_io* io){
    for (int i = 0; i < list_size(cola_blocked_io); i++) {
        bloqueado_io* bloqueado = list_get(cola_blocked_io, i);
        if (string_equals_ignore_case(bloqueado->nombre_io,io->nombre) && bloqueado->estado == LIBRE) {
            bloqueado->estado = OCUPADO;
            ocupar_io(io,bloqueado->proceso);
            log_debug(kernel_log, "IO %s [%d] se ocupa. Se encontro proceso[%d] en la cola blocked io.", io->nombre,io->fd,bloqueado->proceso->pid);
            enviar_solicitud_io(bloqueado->proceso->pid,bloqueado->tiempo,io->fd);
            return;
        }
    }
    log_debug(kernel_log, "IO %s [%d] queda libre. No se encontro ningun proceso en la cola blocked io.", io->nombre,io->fd);
}

void desconectar_io(t_io* io){
    pthread_mutex_lock(&mutex_cola_blocked_io);
    pthread_mutex_lock(&mutex_ios);
    log_warning(kernel_log, "Se desconecta la IO %s", io->nombre);
    finalizar_proceso_en_io(io); // Si estaba ejecutando un proceso, se termina
    if(verificar_si_es_la_ultima_io(io)) finalizar_procesos_bloqueados_por_io(io);
    eliminar_io(io);
    pthread_mutex_unlock(&mutex_cola_blocked_io);
    pthread_mutex_unlock(&mutex_ios);
}


void finalizar_procesos_bloqueados_por_io(t_io* io){
    if(io == NULL){
        return;
    }
    log_trace(kernel_log,"CANTIDAD DE BLOQUEADOS POR IO[%s]:%d",io->nombre,list_size(cola_blocked_io));
    int i = 0;
    while (i < list_size(cola_blocked_io)) {
    bloqueado_io* proceso_bloqueado_io = list_get(cola_blocked_io, i);
    if (string_equals_ignore_case(proceso_bloqueado_io->nombre_io, io->nombre)) {
        t_pcb* proceso = proceso_bloqueado_io->proceso;
        log_debug(kernel_log,"Se finaliza proceso PID<%d> esperando por IO:%s", proceso->pid, proceso_bloqueado_io->nombre_io);
        remover_blocked_io(proceso_bloqueado_io);
        syscall_EXIT(proceso,NULL);
        // No incrementar i porque los elementos se corrieron
    } else {
        i++; // Sólo avanzás si no eliminaste nada
    }
}

}

void finalizar_proceso_en_io(t_io* io){
    if (io->proceso_actual != NULL) {
        t_pcb* proceso = io->proceso_actual;
        log_warning(kernel_log, "IO %s se desconectó mientras era usada por el proceso %d. Proceso finaliza.", io->nombre, proceso->pid);
        remover_proceso_blocked_io(io->proceso_actual);
        syscall_EXIT(io->proceso_actual,NULL);
    }
}