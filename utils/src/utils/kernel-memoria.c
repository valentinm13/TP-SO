#include <utils/headers/kernel-memoria.h>

t_paquete* crear_solicitud_proceso_memoria(uint32_t pid, uint32_t tamanio, char* fileName){
    t_paquete * paquete = crear_paquete(SOLICITUD_NUEVO_PROCESO);
    buffer_add_uint32(paquete->buffer, pid);
    buffer_add_uint32(paquete->buffer, tamanio);
    buffer_add_string(paquete->buffer, fileName);
    return paquete;
}

t_paquete* crear_solicitud_finalizar_proceso_memoria(uint32_t pid){
    t_paquete * paquete = crear_paquete(SOLICITUD_FINALIZAR_PROCESO);
    buffer_add_uint32(paquete->buffer, pid);
    return paquete;
}