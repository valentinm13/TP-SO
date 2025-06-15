#ifndef CPU_CONEXIONES_H
#define CPU_CONEXIONES_H

#include "cpu_gestor.h"

void iniciar_conexiones();

void conectar_a_kernel();
bool realizar_handshake_kernel(int fd_dispatch, int fd_interrupt);
void atender_conexiones_kernel(int fd_dispatch,int fd_interrupt);
void* atender_dispatch(void* arg);
void* atender_interrupt(void* arg);

bool conectar_a_memoria();
t_buffer* traer_instruccion();
uint32_t traer_marco(uint32_t nro_pagina, uint32_t* entradas_nivel);

#endif