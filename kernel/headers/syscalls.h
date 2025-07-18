#ifndef SYSCALLS_H
#define SYSCALLS_H

#include "kernel_funciones.h"

/**************** SYSCALLS ****************/

//SYSCALL INIT PROC
void syscall_INIT_PROC(char* archivo, uint32_t tamanio);
void* ejecutar_init_proc(void* arg);

//SYSCALL IO
typedef struct {
    t_pcb* proceso;
    t_cpu* cpu; // Puede ser NULL
    char* nombre_io;
    uint32_t tiempo;
} t_syscall_io_context;


void syscall_IO(t_pcb* proceso,t_cpu* cpu,char* nombre_io, uint32_t tiempo);
void* syscall_IO_hilo(void* arg);
void ejecutar_io(t_pcb* proceso,t_cpu* cpu,char* nombre_io,uint32_t tiempo);

t_syscall_io_context* crear_t_syscall_io_context(t_pcb* proceso, t_cpu* cpu, char* nombre_io, uint32_t tiempo);
void eliminar_t_syscall_io_context(t_syscall_io_context* ctx);

//SYSCALL EXIT
typedef struct {
    t_pcb* proceso;
    t_cpu* cpu; // puede ser NULL si no aplica
} t_exit_context;

void syscall_EXIT(t_pcb* proceso, t_cpu* cpu);
void* ejecutar_exit(void *arg);
void finalizar_proceso(t_pcb* proceso);

t_exit_context* crear_t_exit_context(t_pcb* proceso, t_cpu* cpu);

//SYSCALL DUMP MEMORY
typedef struct {
    t_pcb* proceso;
    t_cpu* cpu;  // Puede ser NULL si no aplica liberar CPU
} t_syscall_dump_context;

void syscall_DUMP_MEMORY(t_pcb* proceso, t_cpu* cpu);
void* ejecutar_dump_memory(void* arg);
bool callback_dump_proceso(int fd, t_pcb* proceso);
void handler_resultado_dump(t_pcb* proceso, bool exito);

t_syscall_dump_context* crear_t_syscall_dump_context(t_pcb* proceso, t_cpu* cpu);



#endif