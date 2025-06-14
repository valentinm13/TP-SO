#ifndef MEMORIA_CONEXIONES_H
#define MEMORIA_CONEXIONES_H

#include "memoria_gestor.h"
#include "memoria_usuario.h"
#include "conexion_cpu.h"
#include "conexion_kernel.h"

void* manejar_cliente(void* arg);
void iniciar_conexiones();
op_code recibir_handshake_memoria(int fd);

#endif