#ifndef CPU_MEMORIA_H
#define CPU_MEMORIA_H

#include "serializacion.h"
#include "commons/collections/list.h"
#include "commons/string.h"

/*************** SOLICITUD MEMORIA ********************/
typedef struct {
    uint32_t pid;
    uint32_t pc;
}solicitud_memoria;

void enviar_solicitud_instruccion(uint32_t pid,uint32_t pc, int fd_cliente);
solicitud_memoria* recibir_solicitud_instruccion(int fd_cliente);

void enviar_instruccion(char* codigo, char** parametros, int fd_cliente);
t_buffer* recibir_instruccion(int fd_cliente);

#endif