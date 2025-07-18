#ifndef CPU_MMU_H
#define CPU_MMU_H

#include "cpu_gestor.h"
#include "commons/collections/list.h"

uint32_t get_marco(uint32_t nro_pagina);
uint32_t get_direccion_fisica(uint32_t direccion_logica);
uint32_t get_nro_pagina(uint32_t direccion_logica);
uint32_t get_desplazamiento(uint32_t direccion_logica);
uint32_t get_direccion_fisica_pagina(uint32_t nro_pagina);
uint32_t get_direccion_fisica_marco(uint32_t marco);
void limpiar_tlb();

typedef struct {
    uint32_t nro_pagina;
    uint32_t nro_marco;
    uint32_t indice_lru;
    uint32_t indice_fifo;
} t_entrada_tlb;

#endif