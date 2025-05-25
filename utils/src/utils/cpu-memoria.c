#include <utils/headers/cpu-memoria.h>

t_paquete* crear_solicitud_memoria(uint32_t pid, uint32_t pc){
    t_paquete * paquete = crear_paquete(SOLICITUD_MEMORIA);    
    buffer_add_uint32(paquete->buffer,pid);
    buffer_add_uint32(paquete->buffer,pc);
    return paquete;   //Paquete creado
}

void enviar_solicitud_memoria(uint32_t pid,uint32_t pc, int fd_cliente){
    t_paquete* paquete = crear_solicitud_memoria(pid,pc);
    enviar_paquete(paquete,fd_cliente);
    recibir_respuesta_ok(fd_cliente);
}

solicitud_memoria* recibir_solicitud_memoria(int fd_cliente){
    t_buffer* buffer = recibir_buffer(fd_cliente);
    solicitud_memoria* solicitud = malloc(sizeof(solicitud_memoria));
    solicitud -> pid= buffer_read_uint32(buffer);
    solicitud -> pc = buffer_read_uint32(buffer);
    
    eliminar_buffer(buffer);
    enviar_respuesta_ok(fd_cliente);

    return solicitud;
}