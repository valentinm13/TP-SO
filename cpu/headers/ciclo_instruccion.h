#ifndef CICLO_INSTRUCCION_H_
#define CICLO_INSTRUCCION_H_

#include "commons/collections/list.h"
#include "utils/headers/serializacion.h"

typedef enum {
    NOOP,
    READ,
    WRITE,
    GOTO,
    INIT_PROC,
    IO,
    DUMP_MEMORY,
    EXIT
} cod_instruccion;

typedef struct {
    cod_instruccion codigo;
    t_list* parametros;
} t_instruccion;

void ciclo_instruccion();
t_buffer* fetch();
t_instruccion* decode(t_buffer* buffer);
void ejecutar_instruccion(t_instruccion* instruccion);
void chequear_interrupcion();

#endif