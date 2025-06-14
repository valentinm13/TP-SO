#include "../headers/mmu.h"

uint32_t get_marco(uint32_t nro_pagina){
    bool tlb_hit = false;
    if(tlb_hit)
        return 1;
        //TODO get marco from tlb
    
    uint32_t* entradas_nivel = malloc(cant_niveles * sizeof(uint32_t));
    for(int i = 1, i <= cant_niveles, i++) {
        entradas_nivel[i-1] = floor(nro_pagina  / cant_entradas_tabla ^ (cant_niveles - 1)) % cant_entradas_tabla;
    }
    
    // TODO get marco from memoria
    return 1;
}

uint32_t get_direccion_fisica(uint32_t direccion_logica){
    uint32_t marco = get_marco(direccion_logica);


    //Marco * tam_pagina + desplazamiento
    return 1;
}

uint32_t get_direccion_fisica_pagina(uint32_t nro_pagina){
    return 1;
}