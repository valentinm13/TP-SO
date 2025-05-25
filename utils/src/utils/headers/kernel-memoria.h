#ifndef KERNEL_MEMORIA_H
#define KERNEL_MEMORIA_H

#include "serializacion.h"

t_paquete* crear_solicitud_proceso_memoria(uint32_t pid, uint32_t tamanio, char* fileName);
t_paquete* crear_solicitud_finalizar_proceso_memoria(uint32_t pid);

#endif