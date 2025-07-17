#ifndef SYSCALLS_H
#define SYSCALLS_H

#include "kernel_funciones.h"

/**************** SYSCALLS ****************/

//SYSCALL INIT PROC
void syscall_INIT_PROC(char* archivo, uint32_t tamanio);
void* realizar_init_proc(void* arg);

//SYSCALL IO
void syscall_IO(t_pcb* proceso,char* nombre_io, uint32_t tiempo);
void* syscall_IO_hilo(void* arg);
void realizar_io(t_pcb* proceso,char* nombre_io,uint32_t tiempo);

//SYSCALL EXIT
void syscall_EXIT(t_pcb* proceso);
void* realizar_exit(void *arg);

//SYSCALL DUMP MEMORY
void syscall_DUMP_MEMORY(t_pcb* proceso);
void* realizar_dump_memory(void* arg);
bool callback_dump_proceso(int fd, t_pcb* proceso);
void handler_resultado_dump(t_pcb* proceso, bool exito);

//DESALOJO DE PROCESO

void procesar_proceso_desalojado(t_pcb* proceso);
void* desalojo_de_proceso(void *arg);




#endif