#include <utils/headers/kernel-io.h>

/******************************** SOLICITUD IO ***************************/

t_paquete* crear_solicitud_io(uint32_t pid, uint32_t tiempo){
    t_paquete * paquete = crear_paquete(SOLICITUD_IO);
    solicitud_io solicitud_io;
    solicitud_io.pid = pid;
    solicitud_io.tiempo = tiempo;
    buffer_add_uint32(paquete->buffer,solicitud_io.pid);
    buffer_add_uint32(paquete->buffer,solicitud_io.tiempo);
    return paquete;
}

void enviar_solicitud_io(uint32_t pid,uint32_t tiempo, int fd_cliente){
    t_paquete* paquete = crear_solicitud_io(pid,tiempo);
    enviar_paquete(paquete,fd_cliente);
}

solicitud_io recibir_solicitud_io(int fd_cliente){
    t_buffer* buffer = recibir_buffer(fd_cliente);
    solicitud_io solicitud_io;
    solicitud_io.pid = buffer_read_uint32(buffer);
    solicitud_io.tiempo = buffer_read_uint32(buffer);
    eliminar_buffer(buffer);
    return solicitud_io;
}

t_paquete* crear_finalizacion_io(uint32_t pid){
    t_paquete * paquete = crear_paquete(FINALIZACION_IO);
    buffer_add_uint32(paquete->buffer,pid);
    return paquete;
}

void enviar_finalizacion_io(uint32_t pid,int fd_cliente){
    t_paquete* paquete = crear_finalizacion_io(pid);
    enviar_paquete(paquete,fd_cliente);
}

uint32_t recibir_finalizacion_io(int fd_cliente){
    t_buffer* buffer = recibir_buffer(fd_cliente);
    uint32_t pid = buffer_read_uint32(buffer);
    eliminar_buffer(buffer);
    return pid;
}

