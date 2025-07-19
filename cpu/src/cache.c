#include "../headers/cache.h"

t_entrada_cache* get_entrada_cache(uint32_t direccion_logica);
t_entrada_cache* get_reemplazo_by_clock();
t_entrada_cache* get_reemplazo_by_clock_M();
void limpiar_entrada(t_entrada_cache* entrada);
t_entrada_cache* cache_add(uint32_t nro_pagina, void* contenido);
t_entrada_cache* cache_reemplazo(uint32_t nro_pagina, void* contenido);

t_list* _entradas_cache;
uint32_t PUNTERO_CLOCK = 0;

void iniciar_cache(){
    _entradas_cache = list_create();
}

char* cache_get(uint32_t nro_pag, uint32_t desplazamiento){
    t_entrada_cache* entrada = get_entrada_cache(nro_pag);
    if(entrada == NULL)
        return NULL;

    entrada->uso = true;
    char* contenido = (char*) entrada->contenido + desplazamiento;
    return contenido;
}

void cache_set(uint32_t nro_pag, uint32_t desplazamiento, char* valor){
    t_entrada_cache* entrada = get_entrada_cache(nro_pag);
    if(entrada == NULL)
        return;

    entrada->modificado = true;
    uint32_t longitud = strlen(valor);
    memcpy(entrada->contenido + desplazamiento, valor, longitud);
}

t_entrada_cache* get_entrada_cache(uint32_t nro_pagina){
    usleep(RETARDO_CACHE);

    bool _entry_match(void* ptr) {
        t_entrada_cache* entry = (t_entrada_cache*) ptr;
        return nro_pagina == entry->nro_pagina;
    };

    t_entrada_cache* entry = list_find(_entradas_cache, _entry_match);
    
    if(entry!=NULL) {
        log_info(cpu_log, "PID: %d - Cache Hit - Pagina: %d", PID, nro_pagina);
        return entry;
    }
    log_info(cpu_log, "PID: %d - Cache Miss - Pagina: %d", PID, nro_pagina);

    void* contenido = get_contenido_pagina(nro_pagina);
    if(contenido == NULL){
        log_error(cpu_log, "PID: %d - Cache - no se pudo obtener pagina %d de memoria", PID, nro_pagina); //No deberia ocurrir nunca
        return NULL;
    }

    if(list_size(_entradas_cache) < ENTRADAS_CACHE)
        return cache_add(nro_pagina, contenido);
    else if(ENTRADAS_CACHE == list_size(_entradas_cache))
        return cache_reemplazo(nro_pagina, contenido);
    else{
        log_error(cpu_log, "PID: %d - CACHE OVERFLOW", PID); //No deberia ocurrir nunca
        return NULL;
    }
}

t_entrada_cache* cache_add(uint32_t nro_pagina, void* contenido){
    log_info(cpu_log, "PID: %d - Cache Add - Pagina: %d", PID, nro_pagina);
    
    t_entrada_cache* nueva_entrada = malloc(sizeof(t_entrada_cache));
    nueva_entrada->nro_pagina = nro_pagina;
    nueva_entrada->contenido = contenido;
    nueva_entrada->uso = true;
    nueva_entrada->modificado = false;
    
    list_add(_entradas_cache, nueva_entrada);
    PUNTERO_CLOCK = (PUNTERO_CLOCK + 1) % ENTRADAS_CACHE;
    return nueva_entrada;
}

t_entrada_cache* cache_reemplazo(uint32_t nro_pagina, void* contenido) {
    t_entrada_cache* entrada_a_reemplazar = 
        string_equals_ignore_case(REEMPLAZO_CACHE, "CLOCK") ? get_reemplazo_by_clock() :
        string_equals_ignore_case(REEMPLAZO_CACHE, "CLOCK-M") ? get_reemplazo_by_clock_M() : NULL;

    if(entrada_a_reemplazar == NULL){
        log_error(cpu_log, "No se pudo reconocer el algoritmo de reemplazo de la cache.");
        return NULL;
    }

    log_info(cpu_log, "PID: %d - Cache Replace - Pagina: %d -> %d", PID, entrada_a_reemplazar->nro_pagina, nro_pagina);
    log_info(cpu_log, "PID: %d - Cache Add - Pagina: %d", PID, nro_pagina);

    if(entrada_a_reemplazar->modificado)
        actualizar_pagina(entrada_a_reemplazar->nro_pagina, entrada_a_reemplazar->contenido);

    free(entrada_a_reemplazar->contenido);
    
    entrada_a_reemplazar->nro_pagina = nro_pagina;
    entrada_a_reemplazar->contenido = contenido;
    entrada_a_reemplazar->modificado = false;
    entrada_a_reemplazar->uso = true;
    return entrada_a_reemplazar;
}

t_entrada_cache* get_reemplazo_by_clock(){
    t_entrada_cache* entry = list_get(_entradas_cache, PUNTERO_CLOCK);

    while(entry->uso){
        entry->uso = false;

        PUNTERO_CLOCK = (PUNTERO_CLOCK + 1) % ENTRADAS_CACHE;
        entry = list_get(_entradas_cache,PUNTERO_CLOCK);
    }

    return entry;
}

t_entrada_cache* get_reemplazo_by_clock_M() {
    t_entrada_cache* entry;
    int vueltas = 0;
    int puntero_inicial = PUNTERO_CLOCK;

    while (vueltas == 0) {
        entry = list_get(_entradas_cache, PUNTERO_CLOCK);
        PUNTERO_CLOCK = (PUNTERO_CLOCK + 1) % ENTRADAS_CACHE;

        if (!entry->uso && !entry->modificado) 
            return entry; 
        
        if (PUNTERO_CLOCK == puntero_inicial)
            vueltas++;
    }

    while (vueltas == 1) {
        entry = list_get(_entradas_cache, PUNTERO_CLOCK);
        PUNTERO_CLOCK = (PUNTERO_CLOCK + 1) % ENTRADAS_CACHE;

        if (!entry->uso && entry->modificado)
            return entry; 

        entry->uso = false;
        if (PUNTERO_CLOCK == puntero_inicial)
            vueltas++;
    }

    while(vueltas == 2) {
        entry = list_get(_entradas_cache, PUNTERO_CLOCK);
        PUNTERO_CLOCK = (PUNTERO_CLOCK + 1) % ENTRADAS_CACHE;

        if(!entry->uso && !entry->modificado) 
            return entry;
        
        if(PUNTERO_CLOCK == puntero_inicial)
            vueltas++;
    }

    while(vueltas == 3) {
        entry = list_get(_entradas_cache, PUNTERO_CLOCK);
        PUNTERO_CLOCK = (PUNTERO_CLOCK + 1) % ENTRADAS_CACHE;
        
        if (!entry->uso && entry->modificado)
            return entry; 

        if(PUNTERO_CLOCK == puntero_inicial)
            vueltas++;
    }

    return list_get(_entradas_cache, puntero_inicial);
}

void limpiar_entrada(t_entrada_cache* entrada) {
    if (entrada == NULL) return;

    if (entrada->modificado && entrada->contenido != NULL)
        actualizar_pagina(entrada->nro_pagina, entrada->contenido);

    if (entrada->contenido != NULL) {
        free(entrada->contenido);
        entrada->contenido = NULL;
    }

    free(entrada);
}


void limpiar_cache(){
    if (cache_habilitada() && _entradas_cache != NULL) {
        for (int i = 0; i < list_size(_entradas_cache); i++) {
            t_entrada_cache* entrada = list_get(_entradas_cache, i);
            limpiar_entrada(entrada);
        }
        list_clean(_entradas_cache); // no libera, solo vacía
    }
}
