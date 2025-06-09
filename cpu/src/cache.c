#include "../headers/cache.h"

t_list* _entradas_cache;

void iniciar_cache(){
    if(cache_habilitada())
        _entradas_cache = list_create();
}

bool cache_habilitada() {
    return ENTRADAS_CACHE > 0;
}

t_entrada_cache* get_entrada_cache(uint32_t direccion_logica){
    if(!cache_habilitada()){
        return NULL;
    }

    uint32_t nro_pagina = get_nro_pagina(direccion_logica);

    bool _entry_match(void* ptr) {
        t_entrada_cache* entry = (t_entrada_cache*) ptr;
        return nro_pagina == entry->nro_pagina;
    }

    t_entrada_cache* entrada = list_find(_entradas_cache, _entry_match);

    if(entrada == NULL) {
        log_debug(cpu_log, "PID: %d - Cache Miss - Pagina: %d", PID, nro_pagina);

        uint32_t dir_fisica = get_direccion_fisica(direccion_logica);
        log_debug(cpu_log, "traer datos de memoria direccion fisica %d", dir_fisica);
        char* datos_de_memoria = "";//TODO traer datos de memoria

        //TODO algoritmo de reemplazo

        t_entrada_cache* nueva_entrada = malloc(sizeof(t_entrada_cache));
        nueva_entrada->nro_pagina = nro_pagina;
        nueva_entrada->contenido = datos_de_memoria;
        nueva_entrada->modificado = false;

        list_add(_entradas_cache, nueva_entrada);
        log_debug(cpu_log, "PID: %d - Cache Add - Pagina: %d", PID, nro_pagina);
        
        return nueva_entrada;
    }
    else {
        log_debug(cpu_log, "PID: %d - Cache Hit - Pagina: %d", PID, nro_pagina);
        return entrada;
    }
}

void* get(uint32_t direccion_logica){
    if(!cache_habilitada())
        return NULL;

    t_entrada_cache* entrada = get_entrada_cache(direccion_logica);
    entrada->uso = true;
    log_debug(cpu_log, "PID: %d - Acción: LEER- Dirección Física: %d - Valor: %s", PID, get_direccion_fisica(direccion_logica), entrada->contenido);
    return entrada->contenido;
}

void set(uint32_t direccion_logica, char* valor){
    if(!cache_habilitada())
        return;

    t_entrada_cache* entrada = get_entrada_cache(direccion_logica);
    entrada->contenido = valor;
    entrada->modificado = true;
    log_debug(cpu_log, "PID: %d - Acción: ESCRIBIR - Dirección Física: %d - Valor: %s", PID, get_direccion_fisica(direccion_logica), valor);
}

void actualizar_en_memoria(t_entrada_cache* entrada, uint32_t nro_frame){
    log_debug(cpu_log, "PID: %d - Memory Update - Página: %d - Frame: %d", PID, entrada->nro_pagina, nro_frame);
    //TODO actualizar datos en memoria
}

void limpiar_cache(){
    if(!cache_habilitada())
        return;

    void destroy_cache_entry(void* ptr){
        t_entrada_cache* entrada = (t_entrada_cache*)ptr;
        free(entrada->contenido);
        free(entrada);
    }
    list_destroy_and_destroy_elements(_entradas_cache, destroy_cache_entry);
}