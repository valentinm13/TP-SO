#include "../headers/cache.h"
#include "commons/string.h"

t_entrada_cache* get_entrada_cache(uint32_t direccion_logica);
t_entrada_cache* get_reemplazo_by_clock();
t_entrada_cache* get_reemplazo_by_clock_M();
t_entrada_cache* crear_entrada(uint32_t nro_pagina);
void limpiar_entrada(t_entrada_cache* entrada);
void reemplazo(t_entrada_cache* nueva_entrada);

t_list* _entradas_cache;
uint32_t ULTIMO_INDICE_CLOCK = 0;

void iniciar_cache(){
    _entradas_cache = list_create();
}

char* cache_get(uint32_t nro_pag, uint32_t desplazamiento){
    t_entrada_cache* entrada = get_entrada_cache(nro_pag);
    entrada->uso = true;
    return entrada->contenido[desplazamiento];
}

void cache_set(uint32_t nro_pag, uint32_t desplazamiento, char* valor){
    t_entrada_cache* entrada = get_entrada_cache(nro_pag);
    entrada->contenido[desplazamiento] = valor;
    entrada->modificado = true;
}

t_entrada_cache* get_entrada_cache(uint32_t nro_pagina){
    
    //TODO retardo cache

    bool _entry_match(void* ptr) {
        t_entrada_cache* entry = (t_entrada_cache*) ptr;
        return nro_pagina == entry->nro_pagina;
    }

    t_entrada_cache* entrada = list_find(_entradas_cache, _entry_match);
    if(entrada != NULL) {
        log_info(cpu_log, "PID: %d - Cache Hit - Pagina: %d", PID, nro_pagina);
        return entrada;
    }

    log_info(cpu_log, "PID: %d - Cache Miss - Pagina: %d", PID, nro_pagina);

    t_entrada_cache* nueva_entrada = crear_entrada(nro_pagina);

    if(ENTRADAS_CACHE > list_size(_entradas_cache)){
        list_add(_entradas_cache, nueva_entrada);
    }
    else if(ENTRADAS_CACHE == list_size(_entradas_cache)){
        reemplazo(nueva_entrada);
    }
    else
        log_error(cpu_log, "PID: %d - CACHE OVERFLOW", PID); //No deberia ocurrir nunca

    log_info(cpu_log, "PID: %d - Cache Add - Pagina: %d", PID, nro_pagina);
    return nueva_entrada;
}

t_entrada_cache* crear_entrada(uint32_t nro_pagina){
    char** contenido = (char**)malloc(tam_pagina * sizeof(char*));//TODO traer pagina de memoria
        // mmu -> get marco
        //
    t_entrada_cache* nueva_entrada = malloc(sizeof(t_entrada_cache));
    nueva_entrada->nro_pagina = nro_pagina;
    nueva_entrada->contenido = contenido;
    nueva_entrada->uso = true;
    nueva_entrada->modificado = false;
    return nueva_entrada;
}

t_entrada_cache* get_reemplazo_by_clock(){
    t_entrada_cache* entry = list_get(_entradas_cache, ULTIMO_INDICE_CLOCK);

    t_list_iterator* iterator = list_iterator_create(_entradas_cache);

    while(entry->uso == true) {
        entry->uso = false;
        ULTIMO_INDICE_CLOCK = list_iterator_index(iterator);
        
        void* element = list_iterator_next(iterator);
        entry = (t_entrada_cache*) element;

        if(!list_iterator_has_next(iterator)){
            list_iterator_destroy(iterator);
            iterator = list_iterator_create(_entradas_cache);
        }
    }

    list_iterator_destroy(iterator);
    return entry;
}
t_entrada_cache* get_reemplazo_by_clock_M(){
    t_entrada_cache* entry = list_get(_entradas_cache, ULTIMO_INDICE_CLOCK);
    //TODO implementar clock M
    return entry;
}

void limpiar_entrada(t_entrada_cache* entrada){
    if(entrada->modificado){
        uint32_t nro_frame = get_nro_frame(entrada->nro_pagina);
        //TODO actualizar datos en memoria
        log_info(cpu_log, "PID: %d - Memory Update - Página: %d - Frame: %d", PID, entrada->nro_pagina, nro_frame);
    }
    free(entrada->contenido);
    free(entrada);
}

void reemplazo(t_entrada_cache* nueva_entrada) {
    t_entrada_cache* entrada_a_reemplazar = 
        string_equals_ignore_case(REEMPLAZO_CACHE, "CLOCK") ? get_reemplazo_by_clock() :
        string_equals_ignore_case(REEMPLAZO_CACHE, "CLOCK-M") ? get_reemplazo_by_clock_M() : NULL;

    log_debug(cpu_log, "PID: %d - Cache Remove - Pagina: %d", PID, entrada_a_reemplazar->nro_pagina);
    limpiar_entrada(entrada_a_reemplazar);
    list_remove_element(_entradas_cache, entrada_a_reemplazar);
    list_add(_entradas_cache, nueva_entrada);
}

void limpiar_cache(){
    void destroy_cache_entry(void* ptr){
        t_entrada_cache* entrada = (t_entrada_cache*)ptr;
        limpiar_entrada(entrada);
    }
    list_destroy_and_destroy_elements(_entradas_cache, destroy_cache_entry);
}