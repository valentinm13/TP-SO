#include "../headers/cpu_funciones.h"

bool cache_habilitada() {
    return ENTRADAS_CACHE > 0;
}

void instruccion_noop(){
    log_info(cpu_log, "## PID: %d - Ejecutando: NOOP", PID);
}

void instruccion_read(uint32_t direccion_logica, uint32_t tamano){
    log_info(cpu_log, "## PID: %d - Ejecutando: READ - %d %d", PID, direccion_logica, tamano);
    uint32_t nro_pag = get_nro_pagina(direccion_logica);
    uint32_t desplazamiento = get_desplazamiento(direccion_logica);
    if(cache_habilitada()){
        char* datos_de_cache = cache_get(nro_pag, desplazamiento);

        char* datos = malloc(tamano + 1);
        memcpy(datos, datos_de_cache, tamano);
        datos[tamano] = '\0';

        log_info(cpu_log, "PID: %d - Acción: LEER de cache: pagina %d desplazamiento %d - Valor: %s", PID, nro_pag, desplazamiento, datos);
        free(datos);
    }
    else{
        uint32_t direccion_fisica = get_direccion_fisica(direccion_logica);
        if(direccion_fisica == -1){
            log_error(cpu_log, "PID: %d - Acción: LEER - no se pudo obtener direccion fisica para %d", PID, direccion_logica);
            return;
        }
        enviar_solicitud_read(PID,direccion_fisica, tamano, fd_memoria);
        char* datos_de_memoria = recibir_contenido_read(fd_memoria);
        log_info(cpu_log, "PID: %d - Acción: LEER - Dirección Física: %d - Valor: %s", PID, direccion_fisica, datos_de_memoria);
        free(datos_de_memoria);
    }
}

void instruccion_write(uint32_t direccion, char* datos){
    uint32_t nro_pag = get_nro_pagina(direccion);
    uint32_t desplazamiento = get_desplazamiento(direccion);
    log_info(cpu_log, "## PID: %d - Ejecutando: WRITE - %d %s", PID, direccion, datos);
    if(cache_habilitada()){
        cache_set(nro_pag, desplazamiento, datos);
        log_info(cpu_log, "PID: %d - Acción: ESCRIBIR cache: pagina %d desplazamiento %d - Valor: %s", PID, nro_pag, desplazamiento, datos);
    }
    else {
        uint32_t direccion_fisica = get_direccion_fisica(direccion);
        if(direccion_fisica == -1){
            log_error(cpu_log, "PID: %d - Acción: ESCRIBIR - no se pudo obtener direccion fisica para %d", PID, direccion);
            return;
        }
        log_info(cpu_log, "PID: %d - Acción: ESCRIBIR - Dirección Física: %d - Valor: %s", PID, direccion_fisica, datos);
        enviar_solicitud_write(PID,direccion_fisica, datos, fd_memoria);
        if(!recibir_respuesta_ok(fd_memoria))
            log_error(cpu_log, "PID: %d - Error al intentar escribir en memoria.", PID);
    }
    free(datos);
}

void instruccion_goto(uint32_t nuevo_pc){
    log_info(cpu_log, "## PID: %d - Ejecutando: GOTO - %d", PID, nuevo_pc);
    PC = nuevo_pc;
}

void instruccion_init_proc(char* archivo, uint32_t tamano){
    log_info(cpu_log, "## PID: %d - Ejecutando: INIT_PROC - %s %d", PID, archivo, tamano);
    enviar_syscall_INIT_PROC(archivo, tamano, fd_dispatch);
    free(archivo);
}

void instruccion_io(char* dispositivo, uint32_t tiempo){
    log_info(cpu_log, "## PID: %d - Ejecutando: IO - %s %d", PID, dispositivo, tiempo);
    enviar_syscall_IO(dispositivo, tiempo, PC, fd_dispatch);
    free(dispositivo);
    desalojado_por_syscall = true;
}

void instruccion_dump_memory(){
    log_info(cpu_log, "## PID: %d - Ejecutando: DUMP_MEMORY", PID);
    enviar_syscall_DUMP_MEMORY(PC, fd_dispatch);
    desalojado_por_syscall = true;
}

void instruccion_exit(){
    log_info(cpu_log, "## PID: %d - Ejecutando: EXIT", PID);
    enviar_syscall_EXIT(fd_dispatch);
    desalojado_por_syscall = true;
}

void resetear(){
    log_debug(cpu_log, "PID: %d - abandona cpu", PID);
    limpiar_cache();
    limpiar_tlb();
    PID = -1;
    PC = -1;
    interrupcion_pendiente = false;
    desalojado_por_syscall = false;
}