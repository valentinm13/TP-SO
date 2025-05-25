#ifndef CPU_CONEXIONES_H
#define CPU_CONEXIONES_H

#include "cpu_gestor.h"
#include "utils/headers/kernel-cpu.h"
#include "utils/headers/cpu-memoria.h"

void iniciar_conexiones();

void conectar_a_kernel();
bool realizar_handshake_kernel(int fd_dispatch, int fd_interrupt);
void atender_conexiones_kernel(int fd_dispatch,int fd_interrupt);
void* atender_dispatch(void* arg);
void* atender_interrupt(void* arg);

void notificar_finalizacion_cpu();

bool conectar_a_memoria();
t_buffer* traer_instruccion();

#endif