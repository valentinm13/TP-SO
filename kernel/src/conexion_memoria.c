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

bool ejecutar_con_conexion_memoria(t_pcb* proceso, memoria_callback_fn callback, const char* operacion_log, memoria_resultado_fn resultado_handler) {
    int fd = conectar_a_memoria();
    if (fd == -1) {
        log_error(kernel_log, "No se pudo conectar a memoria para %s el proceso %d", operacion_log, proceso->pid);
        if (resultado_handler) resultado_handler(proceso, false);
        return false;
    }

    bool exito = callback(fd, proceso);
    if (exito)
        log_debug(kernel_log, "Se confirmó la solicitud, se pudo %s el proceso con pid %d", operacion_log, proceso->pid);
    else
        log_error(kernel_log, "Se rechazó la solicitud, no se pudo %s el proceso con pid %d", operacion_log, proceso->pid);

    liberar_conexion(fd);

    if (resultado_handler) resultado_handler(proceso, exito);
    return exito;
}


bool callback_enviar_proceso(int fd, t_pcb* proceso) {
    enviar_solicitud_nuevo_proceso(proceso->pid, proceso->tamanio, proceso->file_name, fd);
    return recibir_respuesta_ok(fd);
}

bool callback_finalizar_proceso(int fd, t_pcb* proceso) {
    enviar_solicitud_finalizacion_proceso(proceso->pid, fd);
    return recibir_respuesta_ok(fd);
}

bool callback_suspender_proceso(int fd, t_pcb* proceso) {
    enviar_solicitud_suspension_proceso(proceso->pid, fd);
    return recibir_respuesta_ok(fd);
}

bool callback_des_suspender_proceso(int fd, t_pcb* proceso) {
    enviar_solicitud_des_suspension_proceso(proceso->pid,fd);
    return recibir_respuesta_ok(fd);
}

bool solicitar_memoria_para_proceso(t_pcb* proceso) {
    return ejecutar_con_conexion_memoria(proceso, callback_enviar_proceso, "agregar",NULL);
}

bool solicitar_eliminar_memoria(t_pcb* proceso) {
    return ejecutar_con_conexion_memoria(proceso, callback_finalizar_proceso, "finalizar",NULL);
}

bool solicitar_suspension_de_proceso(t_pcb* proceso) {
    return ejecutar_con_conexion_memoria(proceso, callback_suspender_proceso, "suspender",NULL);
}

bool solicitar_des_suspension_de_proceso(t_pcb* proceso) {
    return ejecutar_con_conexion_memoria(proceso, callback_des_suspender_proceso, "des-suspender",NULL);
}

