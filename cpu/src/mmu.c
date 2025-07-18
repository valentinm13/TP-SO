#include "../headers/mmu.h"

t_list* tlb;
int lru_index;
int fifo_index;

void iniciar_mmu(){
    tlb = list_create();
    lru_index = 0;
    fifo_index = 0;
}

bool tlb_habilitada(){
    return ENTRADAS_TLB > 0;
}

t_entrada_tlb* get_by_lru(){
    void* _lru_compare(void* a, void* b) {
        t_entrada_tlb* entry_a = (t_entrada_tlb*) a;
        t_entrada_tlb* entry_b = (t_entrada_tlb*) b;
        return entry_a->indice_lru <= entry_b->indice_lru ? entry_a : entry_b;
    }

    t_entrada_tlb* entrada_lru = list_get_minimum(tlb, _lru_compare);
    return entrada_lru;
}
bool es_tlb_lru(){
    return string_equals_ignore_case(REEMPLAZO_TLB, "LRU");
}
t_entrada_tlb* get_by_fifo(){
    void* _fifo_compare(void* a, void* b) {
        t_entrada_tlb* entry_a = (t_entrada_tlb*) a;
        t_entrada_tlb* entry_b = (t_entrada_tlb*) b;
        return entry_a->indice_fifo <= entry_b->indice_fifo ? entry_a : entry_b;
    }

    t_entrada_tlb* entrada_fifo = list_get_minimum(tlb, _fifo_compare);
    return entrada_fifo;
}
bool es_tlb_fifo(){
    return string_equals_ignore_case(REEMPLAZO_TLB, "FIFO");
}

void tlb_reemplazo(uint32_t nro_pag, uint32_t marco){
    t_entrada_tlb* entrada_a_reemplazar = 
        es_tlb_fifo() ? get_by_fifo():
        es_tlb_lru() ? get_by_lru() : NULL;
    
    if(entrada_a_reemplazar == NULL) return;
    log_info(cpu_log, "PID: %d - TLB Replace - Pagina: %d -> %d", PID, entrada_a_reemplazar->nro_pagina, nro_pag);
    entrada_a_reemplazar->nro_pagina = nro_pag;
    entrada_a_reemplazar->nro_marco = marco;
    entrada_a_reemplazar->indice_lru = ++lru_index;
    entrada_a_reemplazar->indice_fifo = ++fifo_index;
}

void tlb_add(uint32_t nro_pag, uint32_t marco){
    t_entrada_tlb* nueva_entrada = malloc(sizeof(t_entrada_tlb));
    nueva_entrada->nro_pagina = nro_pag;
    nueva_entrada->nro_marco = marco;
    nueva_entrada->indice_lru = ++lru_index;
    nueva_entrada->indice_fifo = ++fifo_index;
    list_add(tlb, nueva_entrada);
}

t_entrada_tlb* tlb_get(uint32_t nro_pag){
    bool _entry_match(void* ptr) {
        t_entrada_tlb* entry = (t_entrada_tlb*) ptr;
        return nro_pag == entry->nro_pagina;
    }

    t_entrada_tlb* entrada = list_find(tlb, _entry_match);
    return entrada;
}

void limpiar_tlb(){
    if(tlb_habilitada()){
        list_destroy_and_destroy_elements(tlb, free);
    }
}

uint32_t get_nro_pagina(uint32_t direccion_logica){
    return floor(direccion_logica / tam_pagina);
}

uint32_t get_desplazamiento(uint32_t direccion_logica){
    return direccion_logica % tam_pagina;
}

uint32_t get_marco(uint32_t nro_pagina){
    if(tlb_habilitada()){
        t_entrada_tlb* entrada = tlb_get(nro_pagina);
        if(entrada != NULL){
            log_info(cpu_log, "PID: %d - TLB HIT - Pagina: %d", PID, nro_pagina);
            entrada->indice_lru = ++lru_index;
            return entrada->nro_marco;
        }
        log_info(cpu_log, "PID: %d - TLB MISS - Pagina: %d", PID, nro_pagina);
    }
    
    uint32_t* entradas_nivel = malloc(cant_niveles * sizeof(uint32_t));
    for(int i = 1; i <= cant_niveles; i++){
        int exp = cant_niveles - i;
        int divisor = pow(cant_entradas_tabla, exp);
        entradas_nivel[i-1] = (uint32_t)floor(nro_pagina / divisor) % cant_entradas_tabla;
    }

    uint32_t marco = traer_marco(nro_pagina, entradas_nivel);
    if(marco == -1){
        log_error(cpu_log, "PID: %d - Error al intentar obtener marco - pagina %d", PID, nro_pagina);
        return -1;
    }
    
    if(tlb_habilitada()){
        if(list_size(tlb) >= ENTRADAS_TLB)
            tlb_reemplazo(nro_pagina, marco);
        else
            tlb_add(nro_pagina, marco);
    }

    return marco;
}

uint32_t get_direccion_fisica(uint32_t direccion_logica){
    uint32_t nro_pagina = get_nro_pagina(direccion_logica);

    uint32_t marco = get_marco(nro_pagina);
    if(marco == -1)
        return -1;

    uint32_t desplazamiento = get_desplazamiento(direccion_logica);
    
    return (marco * tam_pagina) + desplazamiento;
}

uint32_t get_direccion_fisica_pagina(uint32_t nro_pagina){
    uint32_t marco = get_marco(nro_pagina);

    return get_direccion_fisica_marco(marco);
}

uint32_t get_direccion_fisica_marco(uint32_t marco){
    if(marco == -1)
        return -1;

    return (marco * tam_pagina);
}