#ifndef CPU_FUNCIONES_H
#define CPU_FUNCIONES_H

#include "cpu_gestor.h"
#include "cache.h"
#include "mmu.h"
#include <math.h>

bool cache_habilitada();
uint32_t get_nro_pagina(uint32_t direccion_logica);
uint32_t get_desplazamiento(uint32_t direccion_logica);
void desalojar();

void instruccion_noop();
void instruccion_read(uint32_t direccion, uint32_t tamano);
void instruccion_write(uint32_t direccion, char* datos);
void instruccion_goto(uint32_t nuevo_pc);
void instruccion_init_proc(char* archivo, uint32_t tamano);
void instruccion_io(char* dispositivo, uint32_t tiempo);
void instruccion_dump_memory();
void instruccion_exit();

#endif