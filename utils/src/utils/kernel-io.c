#include <utils/headers/kernel-io.h>

/******************************** SOLICITUD IO ***************************/

t_paquete* crear_solicitud_io(uint32_t pid, uint32_t tiempo){
    t_paquete * paquete = crear_paquete(SOLICITUD_IO);
    buffer_add_uint32(paquete->buffer,pid);
    buffer_add_uint32(paquete->buffer,tiempo);
    return paquete;
}

void enviar_solicitud_io(uint32_t pid,uint32_t tiempo, int fd){
    t_paquete* paquete = crear_solicitud_io(pid,tiempo);
    enviar_paquete(paquete,fd);
}

solicitud_io* recibir_solicitud_io(int fd){
    t_buffer* buffer = recibir_buffer(fd);
    solicitud_io* solicitud_io = malloc(sizeof(solicitud_io));
    solicitud_io->pid = buffer_read_uint32(buffer);
    solicitud_io->tiempo = buffer_read_uint32(buffer);
    eliminar_buffer(buffer);
    return solicitud_io;
}

/******************************** FINALIZACION IO ***************************/

void enviar_finalizacion_io(uint32_t pid,int fd){
    enviar_uint32_t(pid,FINALIZACION_IO,fd);
}

uint32_t recibir_finalizacion_io(int fd){
    return recibir_uint32_t(fd);
}