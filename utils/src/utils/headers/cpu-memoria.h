#ifndef CPU_MEMORIA_H
#define CPU_MEMORIA_H

#include "serializacion.h"

typedef struct {
    uint32_t pid;
    uint32_t pc;
}solicitud_memoria;

t_paquete* crear_solicitud_memoria(uint32_t pid, uint32_t pc);
void enviar_solicitud_memoria(uint32_t pid,uint32_t pc, int fd_cliente);
solicitud_memoria* recibir_solicitud_memoria(int fd_cliente);

#endif