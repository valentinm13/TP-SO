#ifndef KERNEL_CPU_H
#define KERNEL_CPU_H

#include "serializacion.h"
typedef struct {
    uint32_t pid;
    uint32_t pc;
}proceso_a_ejecucion;

typedef struct {
    char* archivo;
    uint32_t tamanio;
    uint32_t pc;
} syscall_init_proc;

typedef struct {
    char* nombre_io;
    uint32_t tiempo;
    uint32_t pc;
} syscall_io;

/************************* Proceso a ejecucion ************************/
t_paquete* crear_proceso_a_ejecucion(uint32_t pid, uint32_t pc);
void enviar_proceso_a_ejecutar(uint32_t pid,uint32_t pc, int fd_cliente);
proceso_a_ejecucion* recibir_proceso_a_ejecucion(int fd_cliente);

/************************* SYSCALL EXIT ************************/
void enviar_syscall_EXIT(int fd_cliente);

/************************* SYSCALL INIT_PROC ************************/
t_paquete* crear_syscall_INIT_PROC(char* archivo, uint32_t tamanio, uint32_t pc);
void enviar_syscall_INIT_PROC(char* archivo, uint32_t tamanio, uint32_t pc,int fd_cliente);
syscall_init_proc* recibir_syscall_INIT_PROC(int fd_cliente);
void liberar_syscall_INIT_PROC(syscall_init_proc* syscall_init_proc);

/************************* SYSCALL IO ************************/
t_paquete* crear_syscall_IO(char* nombre_io,uint32_t tiempo,uint32_t pc);
void enviar_syscall_IO(char* nombre_io,uint32_t tiempo,uint32_t pc,int fd_cliente);
syscall_io* recibir_syscall_IO(int fd_cliente);
void liberar_syscall_IO(syscall_io* syscall_io);

/************************* SYSCALL DUMP MEMORY************************/
t_paquete* crear_syscall_DUMP_MEMORY(uint32_t pc);
void enviar_syscall_DUMP_MEMORY(uint32_t pc,int fd_cliente);
uint32_t recibir_PC(int fd_cliente);


#endif