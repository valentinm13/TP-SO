#include "../headers/conexion_memoria.h"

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


bool enviar_memory_dump(t_pcb* proceso){
    int fd_memoria = conectar_a_memoria();
    if(fd_memoria == -1) {
        log_error(kernel_log, "No se pudo conectar a memoria para solicitar Memory-DUMP del proceso %d", proceso->pid);
        return false;
    }
    enviar_solicitud_memory_dump(proceso->pid,fd_memoria);
    if(recibir_respuesta_ok(fd_memoria)) {
        log_info(kernel_log, "Se hace DUMP del proceso con pid %d", proceso->pid);
        liberar_conexion(fd_memoria);
        return true;
    }
    log_info(kernel_log, "No se pudo hacer DUMP del proceso con pid %d", proceso->pid);
    liberar_conexion(fd_memoria);
    return false;
}

bool enviar_proceso_a_memoria(t_pcb* proceso){
    int fd_memoria = conectar_a_memoria();
    if(fd_memoria == -1) {
        log_error(kernel_log, "No se pudo conectar a memoria para enviar el proceso %d", proceso->pid);
        return false;
    }
    enviar_solicitud_nuevo_proceso(proceso->pid,proceso->tamanio,proceso->file_name,fd_memoria);
    if(recibir_respuesta_ok(fd_memoria)) {
        log_info(kernel_log, "Se pudo agregar a memoria el proceso con pid %d", proceso->pid);
        liberar_conexion(fd_memoria);
        return true;
    }
    log_info(kernel_log, "No se pudo agregar a memoria el proceso con pid %d", proceso->pid);
    liberar_conexion(fd_memoria);
    return false;
   
}

bool solicitar_eliminar_memoria(t_pcb* proceso){
    int fd_memoria = conectar_a_memoria();
    if(fd_memoria == -1) {
        log_error(kernel_log, "No se pudo conectar a memoria para finalizar el proceso %d", proceso->pid);
        return false;
    }
    enviar_solicitud_finalizacion_proceso(proceso->pid,fd_memoria);
    if(recibir_respuesta_ok(fd_memoria)) {
        log_info(kernel_log, "Se confirmo la finalizacion del proceso con pid %d", proceso->pid);
        liberar_conexion(fd_memoria);
        return true;
    }
    log_error(kernel_log, "Se rechazo la finalizacion del proceso con pid %d", proceso->pid);
    liberar_conexion(fd_memoria);
    return false;
}