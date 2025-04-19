#ifndef CPU_CONEXIONES_H
#define CPU_CONEXIONES_H

#include "cpu_gestor.h"

void iniciar_conexiones();

bool realizar_handshake_kernel(int fd_dispatch, int fd_interrupt);
void atender_conexiones_kernel(int fd_dispatch,int fd_interrupt);
void* atender_dispatch(void* arg);
void* atender_interrupt(void* arg);

void conectar_a_kernel();

int conectar_a_memoria();


#endif