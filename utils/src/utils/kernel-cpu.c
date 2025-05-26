#include <utils/headers/kernel-cpu.h>

t_paquete* crear_solicitud_cpu(uint32_t pid, uint32_t pc){
    t_paquete * paquete = crear_paquete(SOLICITUD_CPU);
    buffer_add_uint32(paquete->buffer,pid);
    buffer_add_uint32(paquete->buffer,pc);
    return paquete;
}

void enviar_solicitud_cpu(uint32_t pid,uint32_t pc, int fd_cliente){
    t_paquete* paquete = crear_solicitud_cpu(pid,pc);
    enviar_paquete(paquete,fd_cliente);
}

solicitud_cpu* recibir_solicitud_cpu(int fd_cliente){
    t_buffer* buffer = recibir_buffer(fd_cliente);
    solicitud_cpu* solicitud_de_cpu = malloc(sizeof(solicitud_cpu));
    
    solicitud_de_cpu->pid = buffer_read_uint32(buffer);
    solicitud_de_cpu->pc = buffer_read_uint32(buffer);
    eliminar_buffer(buffer);
    return solicitud_de_cpu;
}

void enviar_finalizacion_cpu(uint32_t pid,uint32_t pc, int fd_cliente){
    t_paquete* paquete = crear_paquete(FINALIZACION_CPU);
    buffer_add_uint32(paquete->buffer, pid);
    buffer_add_uint32(paquete->buffer, pc);
    enviar_paquete(paquete, fd_cliente);
}

finalizacion_cpu* recibir_finalizacion_cpu(int fd_cliente){
    t_buffer* buffer = recibir_buffer(fd_cliente);
    finalizacion_cpu* finalizacion = malloc(sizeof(finalizacion_cpu));

    finalizacion->pid = buffer_read_uint32(buffer);
    finalizacion->pc = buffer_read_uint32(buffer);
    eliminar_buffer(buffer);
    return finalizacion;
}