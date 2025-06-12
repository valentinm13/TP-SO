#if !defined(CONEXION_KERNEL_H)
#define CONEXION_KERNEL_H

#include "memoria_gestor.h"
#include "memory_dump.h"
#include "suspension.h"


void atender_kernel(int fd);
void atender_solicitud_de_instruccion(int fd);

#endif // CONEXION_KERNEL_H
