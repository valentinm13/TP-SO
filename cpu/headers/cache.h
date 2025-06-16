#ifndef CPU_CACHE_H
#define CPU_CACHE_H

#include "cpu_gestor.h"
#include "commons/string.h"

void iniciar_cache();
void* cache_get(uint32_t direccion_logica, uint32_t desplazamiento);
void cache_set(uint32_t direccion_logica, uint32_t desplazamiento, void* valor);
void limpiar_cache();

typedef struct {
    uint32_t nro_pagina;
    void* contenido;
    bool uso;
    bool modificado;
} t_entrada_cache;

#endif