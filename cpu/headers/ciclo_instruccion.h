#ifndef CICLO_INSTRUCCION_H_
#define CICLO_INSTRUCCION_H_

#include "commons/string.h"
#include "cpu_funciones.h"
#include "cpu_conexiones.h"
#include "cpu_gestor.h"
#include "mmu.h"

void fetch();
void decode(t_buffer* buffer);
void chequear_interrupcion();

#endif