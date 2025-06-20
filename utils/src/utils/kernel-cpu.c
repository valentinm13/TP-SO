#include <utils/headers/kernel-cpu.h>

/************************* Proceso a ejecucion ************************/
t_paquete* crear_proceso_a_ejecucion(uint32_t pid, uint32_t pc){
    t_paquete * paquete = crear_paquete(PROCESO_A_EXEC);
    buffer_add_uint32(paquete->buffer,pid);
    buffer_add_uint32(paquete->buffer,pc);
    return paquete;
}

void enviar_proceso_a_ejecutar(uint32_t pid,uint32_t pc, int fd){
    t_paquete* paquete = crear_proceso_a_ejecucion(pid,pc);
    enviar_paquete(paquete,fd);
}

proceso_kernel_cpu* recibir_proceso_a_ejecucion(int fd){
    t_buffer* buffer = recibir_buffer(fd);
    proceso_kernel_cpu* proceso_kernel_cpu = malloc(sizeof(proceso_kernel_cpu));
    proceso_kernel_cpu->pid = buffer_read_uint32(buffer);
    proceso_kernel_cpu->pc = buffer_read_uint32(buffer);
    eliminar_buffer(buffer);
    return proceso_kernel_cpu;
}

/************************* SYSCALL EXIT ************************/
void enviar_syscall_EXIT(int fd){
    t_paquete* paquete = crear_paquete(SYSCALL_EXIT);
    enviar_paquete(paquete, fd);
}

/************************* SYSCALL INIT_PROC ************************/
t_paquete* crear_syscall_INIT_PROC(char* archivo, uint32_t tamanio, uint32_t pc){
    t_paquete * paquete = crear_paquete(SYSCALL_INIT_PROC);
    buffer_add_string(paquete->buffer,archivo);
    buffer_add_uint32(paquete->buffer,tamanio);
    buffer_add_uint32(paquete->buffer,pc);
    return paquete;
}

void enviar_syscall_INIT_PROC(char* archivo, uint32_t tamanio, uint32_t pc,int fd){//TODO Borrar PC
    t_paquete* paquete = crear_syscall_INIT_PROC(archivo,tamanio,pc);
    enviar_paquete(paquete,fd);

}

syscall_init_proc* recibir_syscall_INIT_PROC(int fd){
    t_buffer* buffer = recibir_buffer(fd);
    syscall_init_proc* syscall_init_proc= malloc(sizeof(syscall_init_proc));
    syscall_init_proc->archivo = buffer_read_string(buffer);
    syscall_init_proc->tamanio = buffer_read_uint32(buffer);
    syscall_init_proc->pc= buffer_read_uint32(buffer);
    eliminar_buffer(buffer);
    return syscall_init_proc;
}

void liberar_syscall_INIT_PROC(syscall_init_proc* syscall_init_proc){
    if(syscall_init_proc){
        free(syscall_init_proc->archivo);
        free(syscall_init_proc);
    }
}

/************************* SYSCALL IO ************************/
t_paquete* crear_syscall_IO(char* nombre_io,uint32_t tiempo,uint32_t pc){
    t_paquete * paquete = crear_paquete(SYSCALL_IO);
    buffer_add_string(paquete->buffer,nombre_io);
    buffer_add_uint32(paquete->buffer,tiempo);
    buffer_add_uint32(paquete->buffer,pc);
    return paquete;
}

void enviar_syscall_IO(char* nombre_io,uint32_t tiempo,uint32_t pc,int fd){
    t_paquete* paquete = crear_syscall_IO(nombre_io,tiempo,pc);
    enviar_paquete(paquete,fd);
}

syscall_io* recibir_syscall_IO(int fd){
    t_buffer* buffer = recibir_buffer(fd);
    syscall_io* syscall_io = malloc(sizeof(syscall_io));
    syscall_io->nombre_io = buffer_read_string(buffer);
    syscall_io->tiempo = buffer_read_uint32(buffer);
    syscall_io->pc = buffer_read_uint32(buffer);
    eliminar_buffer(buffer);
    return syscall_io;
}

void liberar_syscall_IO(syscall_io* syscall_io){
    if(syscall_io){
        free(syscall_io->nombre_io);
        free(syscall_io);
    }
}

/************************* SYSCALL DUMP MEMORY************************/

void enviar_syscall_DUMP_MEMORY(uint32_t pc,int fd){
    enviar_uint32_t(pc,SYSCALL_DUMP_MEMORY,fd);
}

uint32_t recibir_PC(int fd){
    return recibir_uint32_t(fd);
}

/**************************** DESALOJO ******************************/

t_paquete* crear_desalojo_interrupcion(uint32_t pid, uint32_t pc){
    t_paquete * paquete = crear_paquete(DESALOJO_INTERRUPCION);
    buffer_add_uint32(paquete->buffer,pid);
    buffer_add_uint32(paquete->buffer,pc);
    return paquete;
}

void enviar_desalojo_interrupcion(uint32_t pid, uint32_t pc, int fd){
    t_paquete* paquete = crear_desalojo_interrupcion(pid, pc);
    enviar_paquete(paquete, fd);
}

proceso_kernel_cpu* recibir_desalojo_interrupcion(int fd){
    t_buffer* buffer = recibir_buffer(fd);
    proceso_kernel_cpu* proceso = malloc(sizeof(proceso));
    proceso->pid = buffer_read_uint32(buffer);
    proceso->pc = buffer_read_uint32(buffer);
    eliminar_buffer(buffer);
    return proceso;
}

/**************************** INTERRUPCION ******************************/

void enviar_interrupion(int fd){
    t_paquete* paquete = crear_paquete(INTERRUPCION);
    enviar_paquete(paquete,INTERRUPCION);
}

