#ifndef CPU_CACHE_H
#define CPU_CACHE_H

#include "cpu_gestor.h"
#include "mmu.h"

void iniciar_cache();
bool cache_habilitada();
void* get(uint32_t direccion_logica);
void set(uint32_t direccion_logica, char* valor);
void limpiar_cache();

typedef struct {
    uint32_t nro_pagina;
    char* contenido;
    bool uso;
    bool modificado;
} t_entrada_cache;

#endif