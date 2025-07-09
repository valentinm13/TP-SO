#ifndef CICLO_INSTRUCCION_H_
#define CICLO_INSTRUCCION_H_

#include "commons/string.h"
#include "cpu_funciones.h"
#include "cpu_conexiones.h"
#include "cpu_gestor.h"

void iniciar_ciclo_instruccion();
t_buffer* fetch();
void decode_execute(t_buffer* buffer);
void chequear_interrupcion();

#endif