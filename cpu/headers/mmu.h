#ifndef CPU_MMU_H
#define CPU_MMU_H

#include "cpu_gestor.h"

uint32_t get_nro_frame(uint32_t direccion_logica);
uint32_t get_direccion_fisica(uint32_t direccion_logica);

#endif