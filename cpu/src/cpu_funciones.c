#include "../headers/cpu_funciones.h"

bool cache_habilitada() {
    return ENTRADAS_CACHE > 0;
}

void instruccion_noop(){
    log_info(cpu_log, "## PID: %d - Ejecutando: NOOP", PID);
    PC++;
}

void instruccion_read(uint32_t direccion, uint32_t tamano){
    uint32_t nro_pag = get_nro_pagina(direccion);
    uint32_t direccion_fisica = get_direccion_fisica(direccion);
    uint32_t desplazamiento = get_desplazamiento(direccion);
    log_info(cpu_log, "## PID: %d - Ejecutando: READ - %d %d", PID, direccion, tamano);
    if(cache_habilitada()){
        char* datos_de_cache = cache_get(nro_pag, desplazamiento);
        log_info(cpu_log, "PID: %d - Acción: LEER - Dirección Física: %d - Valor: %s", PID, direccion_fisica, datos_de_cache);
    }
    else{
        enviar_solicitud_read(direccion_fisica, tamano, fd_memoria);
        char* datos_de_memoria = recibir_contenido_read(fd_memoria);
        log_info(cpu_log, "PID: %d - Acción: LEER - Dirección Física: %d - Valor: %s", PID, direccion_fisica, datos_de_memoria);
        PC++;
    }
}

void instruccion_write(uint32_t direccion, char* datos){
    uint32_t nro_pag = get_nro_pagina(direccion);
    uint32_t direccion_fisica = get_direccion_fisica(direccion);
    uint32_t desplazamiento = get_desplazamiento(direccion);
    log_info(cpu_log, "## PID: %d - Ejecutando: WRITE - %d %s", PID, direccion, datos);
    log_info(cpu_log, "PID: %d - Acción: ESCRIBIR - Dirección Física: %d - Valor: %s", PID, direccion_fisica, datos);
    if(cache_habilitada()){
        cache_set(nro_pag, desplazamiento, datos);
    }
    else {
        enviar_solicitud_write(direccion_fisica, datos, fd_memoria);
        if(!recibir_respuesta_ok(fd_memoria))
            log_error(cpu_log, "PID: %d - Error al intentar escribir en memoria.", PID);
    }
    free(datos);
    PC++;
}

void instruccion_goto(uint32_t nuevo_pc){
    log_info(cpu_log, "## PID: %d - Ejecutando: GOTO - %d", PID, nuevo_pc);
    PC = nuevo_pc;
}

void instruccion_init_proc(char* archivo, uint32_t tamano){
    log_info(cpu_log, "## PID: %d - Ejecutando: INIT_PROC - %s %d", PID, archivo, tamano);
    enviar_syscall_INIT_PROC(archivo, tamano, 0, fd_dispatch);
    recibir_respuesta_ok(fd_dispatch);
    free(archivo);
    PC++;
}

void instruccion_io(char* dispositivo, uint32_t tiempo){
    log_info(cpu_log, "## PID: %d - Ejecutando: IO - %s %d", PID, dispositivo, tiempo);
    PC++;
    enviar_syscall_IO(dispositivo, tiempo, PC, fd_dispatch);
    free(dispositivo);
    resetear();
}

void instruccion_dump_memory(){
    log_info(cpu_log, "## PID: %d - Ejecutando: DUMP_MEMORY", PID);
    PC++;
    enviar_syscall_DUMP_MEMORY(PC, fd_dispatch);
    resetear();
}

void instruccion_exit(){
    log_info(cpu_log, "## PID: %d - Ejecutando: EXIT", PID);
    resetear();
    enviar_syscall_EXIT(fd_dispatch);
}

void resetear(){
    log_debug(cpu_log, "PID: %d - abandona cpu", PID);
    interrupcion_pendiente = false;
    PID = -1;
    PC = -1;
}