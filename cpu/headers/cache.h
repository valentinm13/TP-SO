#ifndef CPU_CACHE_H
#define CPU_CACHE_H

#include "cpu_gestor.h"
#include "commons/string.h"

void iniciar_cache();
char* cache_get(uint32_t nro_pag, uint32_t desplazamiento);
void cache_set(uint32_t nro_pag, uint32_t desplazamiento, char* valor);
void limpiar_cache();

typedef struct {
    uint32_t nro_pagina;
    void* contenido;
    bool uso;
    bool modificado;
} t_entrada_cache;

#endif