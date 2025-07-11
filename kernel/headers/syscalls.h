#ifndef SYSCALLS_H
#define SYSCALLS_H

#include "kernel_funciones.h"
#include "planificador_a_corto_plazo.h"

// Funciones para probar planificacion
void probar_planificar_lp(void);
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
bool callback_dump_proceso(int fd, t_pcb* proceso);
void handler_resultado_dump(t_pcb* proceso, bool exito);

// Funciones para agregar a lista
void agregar_proceso_a_new(t_pcb* proceso);
void agregar_proceso_a_ready(t_pcb* proceso);
void agregar_proceso_a_susp_ready(t_pcb* proceso);
void agregar_proceso_a_blocked_io(t_pcb* proceso,char*nombre,uint32_t tiempo);

void cambiar_proceso_a_ready_correspondiente(t_pcb* proceso);


// Funciones de planificación
void intentar_iniciar_procesos();
bool hay_proceso_disponible(t_pcb** proceso, t_list** lista_origen);

void manejar_planificacion_new(t_pcb* proceso);
void aplicar_planificacion_cola_new_o_susp_ready(t_list* lista, t_pcb* proceso);
bool intentar_cargar_en_memoria_y_ready(t_list* lista, t_pcb* proceso);

void aplicar_planificacion_cola_ready(t_pcb* proceso);






#endif