#include "../headers/cpu_funciones.h"

bool cache_habilitada() {
    return ENTRADAS_CACHE > 0;
}

uint32_t get_nro_pagina(uint32_t direccion_logica){
    return floor(direccion_logica / tam_pagina);
}

char* instruccion_read(uint32_t direccion){
    uint32_t direccion_fisica = get_direccion_fisica(direccion);
    if(cache_habilitada()){
        char* datos_de_cache = cache_get(direccion);
        log_info(cpu_log, "PID: %d - Acción: LEER - Dirección Física: %d - Valor: %s", PID, direccion_fisica, datos_de_cache);
        return datos_de_cache;
    }

    char* datos_de_memoria = "";//TODO traer datos de memoria
    log_info(cpu_log, "PID: %d - Acción: LEER - Dirección Física: %d - Valor: %s", PID, direccion_fisica, datos_de_memoria);
    return datos_de_memoria;
}

void instruccion_write(uint32_t direccion, char* datos){
    uint32_t direccion_fisica = get_direccion_fisica(direccion);
    log_info(cpu_log, "PID: %d - Acción: ESCRIBIR - Dirección Física: %d - Valor: %s", PID, direccion_fisica, datos);
    if(cache_habilitada()){
        cache_set(direccion, datos);
    }
    else {
        //TODO actualizar datos en memoria
    }
}