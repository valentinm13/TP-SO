#include <utils/headers/kernel-memoria.h>

/***************** SOLICITUD NUEVO PROCESO ******************/

t_paquete* crear_solicitud_nuevo_proceso(uint32_t pid, uint32_t tamanio, char* file_name){
    t_paquete* paquete = crear_paquete(SOLICITUD_NUEVO_PROCESO);
    buffer_add_uint32(paquete->buffer, pid);
    buffer_add_uint32(paquete->buffer, tamanio);
    buffer_add_string(paquete->buffer, file_name);
    return paquete;
}

void enviar_solicitud_nuevo_proceso(uint32_t pid, uint32_t tamanio, char* file_name,int fd){
    t_paquete* paquete = crear_solicitud_nuevo_proceso(pid,tamanio,file_name);
    enviar_paquete(paquete,fd);
}

solicitud_nuevo_proceso* recibir_solicitud_nuevo_proceso(int fd){
    t_buffer* buffer = recibir_buffer(fd);
    solicitud_nuevo_proceso* solicitud_nuevo_proceso = malloc(sizeof(solicitud_nuevo_proceso));
    solicitud_nuevo_proceso->pid = buffer_read_uint32(buffer);
    solicitud_nuevo_proceso->tamanio = buffer_read_uint32(buffer);
    solicitud_nuevo_proceso->file_name = buffer_read_string(buffer);
    eliminar_buffer(buffer);
    return solicitud_nuevo_proceso;
}

void liberar_solicitud_nuevo_proceso(solicitud_nuevo_proceso* solicitud_nuevo_proceso){
    if(solicitud_nuevo_proceso){
        free(solicitud_nuevo_proceso->file_name);
        free(solicitud_nuevo_proceso);
    }
}


/***************** SOLICITUD FINALIZACION PROCESO ******************/

t_paquete* crear_solicitud_finalizacion_proceso(uint32_t pid){
    t_paquete * paquete = crear_paquete(SOLICITUD_FINALIZAR_PROCESO);
    buffer_add_uint32(paquete->buffer, pid);
    return paquete;
}

void enviar_solicitud_finalizacion_proceso(uint32_t pid,int fd){
    t_paquete* paquete = crear_solicitud_finalizacion_proceso(pid);
    enviar_paquete(paquete,fd);
}

uint32_t recibir_solicitud_finalizacion_proceso(int fd){
    t_buffer* buffer = recibir_buffer(fd);
    uint32_t pid = buffer_read_uint32(buffer);
    eliminar_buffer(buffer);
    return pid;
}