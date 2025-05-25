#ifndef KERNEL_CONEXIONES_H
#define KERNEL_CONEXIONES_H

#include "syscalls.h"
#include "utils/headers/kernel-memoria.h"

void iniciar_conexiones();

/********************* IO **************************/
void* manejar_cliente_io(void* arg);
void atender_io(t_io* io);

bool verificar_finalizacion_io(uint32_t pid,t_io* io);
void finalizar_uso_io(t_io* io);
void buscar_proceso_bloqueado(t_io* io);
void desconectar_io(t_io* io);

/********************** CPU ************************/
void* manejar_cliente_cpu_dispatch(void* arg);
void atender_cpu_dispatch(t_cpu* cpu);

void* manejar_cliente_cpu_interrupt(void* arg);
void atender_cpu_interrupt(t_cpu* cpu);
// void atender_cpu_interrupt(int fd_cliente, char* id_cpu);

int conectar_a_memoria();
bool enviar_proceso_a_memoria(t_pcb* p);
bool solicitar_eliminar_memoria(t_pcb* proceso);

#endif