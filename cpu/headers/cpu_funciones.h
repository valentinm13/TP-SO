#ifndef CPU_FUNCIONES_H
#define CPU_FUNCIONES_H

#include "cpu_gestor.h"
#include "cache.h"
#include "mmu.h"
#include <math.h>

bool cache_habilitada();
uint32_t get_nro_pagina(uint32_t direccion_logica);
char* instruccion_read(uint32_t direccion);
void instruccion_write(uint32_t direccion, char* datos);

#endif