#ifndef MEMORIA_CONEXIONES_H
#define MEMORIA_CONEXIONES_H

#include "memoria_gestor.h"
#include "memoria_mock.h"
#include "utils/headers/cpu-memoria.h"
#include "utils/headers/kernel-memoria.h"

void atender_CPU(int fd_cliente);
void atender_kernel(int fd_cliente);

void* manejar_cliente(void* arg);
void iniciar_conexiones();
op_code recibir_handshake_memoria(int fd_cliente);
void reservar_memoria_para_proceso(solicitud_nuevo_proceso* solicitud_nuevo_proceso, int fd);
void liberar_memoria_proceso(uint32_t pid,int fd_cliente);
void atender_solicitud_de_instruccion(int fd_cliente);

#endif