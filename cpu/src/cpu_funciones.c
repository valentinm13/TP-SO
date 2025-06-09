#include "../headers/cpu_funciones.h"

char* instruccion_read(uint32_t direccion){
    uint32_t direccion_fisica = get_direccion_fisica(direccion);
    char* valor = "algo";
    log_debug(cpu_log, "PID: %d - Acción: LEER - Dirección Física: %d - Valor: %s", PID, direccion_fisica, valor);
    return valor;
}

void instruccion_write(int direccion, char* datos){
    uint32_t direccion_fisica = get_direccion_fisica(direccion);
    log_debug(cpu_log, "PID: %d - Acción: ESCRIBIR - Dirección Física: %d - Valor: %s", PID, direccion_fisica, datos);
}

uint32_t get_nro_pagina(uint32_t direccion_logica){
    return floor(direccion_logica / tam_pagina);
}