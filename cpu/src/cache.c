#include "../headers/cache.h"
#include "commons/string.h"

t_list* _entradas_cache;
uint32_t ULTIMO_INDICE_CLOCK = 0;
t_entrada_cache* get_entrada_cache(uint32_t direccion_logica);
t_entrada_cache* get_reemplazo_by_clock();
t_entrada_cache* get_reemplazo_by_clock_M();
void limpiar_entrada(t_entrada_cache* entrada);
void reemplazo(t_entrada_cache* nueva_entrada);

void iniciar_cache(){
    _entradas_cache = list_create();
}

char* cache_get(uint32_t direccion_logica){
    t_entrada_cache* entrada = get_entrada_cache(direccion_logica);
    entrada->uso = true;
    return entrada->contenido;
}

void cache_set(uint32_t direccion_logica, char* valor){
    t_entrada_cache* entrada = get_entrada_cache(direccion_logica);
    entrada->contenido = valor;
    entrada->modificado = true;
}

t_entrada_cache* get_entrada_cache(uint32_t direccion_logica){
    uint32_t nro_pagina = get_nro_pagina(direccion_logica);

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

    char* datos_de_memoria = "";//TODO traer datos de memoria
    t_entrada_cache* nueva_entrada = malloc(sizeof(t_entrada_cache));
    nueva_entrada->nro_pagina = nro_pagina;
    nueva_entrada->direccion_logica = direccion_logica;
    nueva_entrada->contenido = datos_de_memoria;
    nueva_entrada->uso = true;
    nueva_entrada->modificado = false;

    if(ENTRADAS_CACHE > list_size(_entradas_cache)){
        list_add(_entradas_cache, nueva_entrada);
    }
    else if(ENTRADAS_CACHE == list_size(_entradas_cache)){
        reemplazo(nueva_entrada);
    }

    log_info(cpu_log, "PID: %d - Cache Add - Pagina: %d", PID, nro_pagina);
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
    return entry;
}

void reemplazo(t_entrada_cache* nueva_entrada) {
        t_entrada_cache* entrada_a_reemplazar = 
            string_equals_ignore_case(REEMPLAZO_CACHE, "CLOCK") ? get_reemplazo_by_clock() :
            string_equals_ignore_case(REEMPLAZO_CACHE, "CLOCK-M") ? get_reemplazo_by_clock_M() : NULL;

        log_debug(cpu_log, "PID: %d - Cache Remove - Pagina: %d", PID, entrada_a_reemplazar->nro_pagina);
        limpiar_entrada(entrada_a_reemplazar);
        list_remove_element(_entradas_cache, entrada_a_reemplazar);
}

void limpiar_entrada(t_entrada_cache* entrada){
    if(entrada->modificado){
        uint32_t nro_frame = get_nro_frame(entrada->direccion_logica);
        //TODO actualizar datos en memoria
        log_info(cpu_log, "PID: %d - Memory Update - Página: %d - Frame: %d", PID, entrada->nro_pagina, nro_frame);
    }
    free(entrada->contenido);
    free(entrada);
}

void limpiar_cache(){
    void destroy_cache_entry(void* ptr){
        t_entrada_cache* entrada = (t_entrada_cache*)ptr;
        limpiar_entrada(entrada);
    }
    list_destroy_and_destroy_elements(_entradas_cache, destroy_cache_entry);
}