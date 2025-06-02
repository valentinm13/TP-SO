#ifndef SYSCALLS_H
#define SYSCALLS_H

#include "kernel_funciones.h"
#include "conexion_memoria.h"

// Funciones para probar planificacion
void probar_planificar_lp(void);
void probar_susp_ready(char* archivo,uint32_t tamanio);
void probar_io();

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

// Funciones para agregar a lista
void agregar_proceso_a_new(t_pcb* proceso);
void agregar_proceso_a_ready(t_pcb* proceso);
void agregar_proceso_a_susp_ready(t_pcb* proceso);
void agregar_proceso_a_blocked_io(t_pcb* proceso,char*nombre,uint32_t tiempo);


// Funciones de planificación
void intentar_iniciar_procesos(void);
bool intentar_transicionar_a_ready(t_pcb* proceso, t_list* lista);
void probar_transicionar_por_algoritmo(t_list* lista,t_pcb* proceso);
void algoritmo_PMCP(t_pcb* proceso,t_list* lista);






#endif