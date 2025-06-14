#include "../headers/mmu.h"

uint32_t get_nro_frame(uint32_t direccion_logica){
    return 1;
}

uint32_t get_direccion_fisica(uint32_t direccion_logica){
    //chequear tlb

    //Marco * tam_pagina + desplazamiento
    return 1;
}

uint32_t get_direccion_fisica_pagina(uint32_t nro_pagina){
    return 1;
}