#ifndef IO_CONEXION_H
#define IO_CONEXION_H

#include "io_gestor.h"

void iniciar_conexion();
void atender_kernel(int fd_cliente);
void realizar_solicitud_io(int fd_cliente);

#endif