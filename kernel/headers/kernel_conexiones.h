#ifndef KERNEL_CONEXIONES_H
#define KERNEL_CONEXIONES_H

#include "kernel_gestor.h"

void iniciar_conexiones();

void* manejar_cliente_io(void* arg);
void atender_io(int fd_cliente);

void* manejar_cliente_cpu_dispatch(void* arg);
void atender_cpu_dispatch(int fd_cliente, char* id_cpu);

void* manejar_cliente_cpu_interrupt(void* arg);
void atender_cpu_interrupt(int fd_cliente, char* id_cpu);

int conectar_a_memoria();
bool enviar_proceso_a_memoria(t_pcb* p);
bool solicitar_eliminar_memoria(t_pcb* proceso);

#endif



