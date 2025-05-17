#include "../headers/cpu_conexiones.h"
#include "../headers/cpu_gestor.h"
#include "../headers/ciclo_instruccion.h"

void ciclo_instruccion(){
    t_instruccion* instruccion = fetch();
    ejecutar_instruccion(instruccion);
    chequear_interrupcion();
}

t_instruccion* fetch(){
    // traer instruccion de memoria
    log_debug(cpu_log, "Traer instruccion para PID %d PC %d", PID, PC);
    t_instruccion* instruccion = malloc(sizeof(t_instruccion));
    instruccion->codigo = NOOP;
    log_debug(cpu_log, "Recibida instruccion %d", instruccion->codigo);
    return instruccion;
}

void ejecutar_instruccion(t_instruccion* instruccion) {
    log_debug(cpu_log, "Ejecutando instruccion %d", instruccion->codigo);
    PC++;
    switch (instruccion->codigo) {
        case NOOP:
            log_debug(cpu_log, "NOOP");
        break;
        case READ:
        
        break;
        case WRITE:

        break;
        case GOTO:
            PC = *(uint32_t*)list_get(instruccion->parametros, 0);
        break;
        case IO:
            //avisar a kernel
        break;
        case INIT_PROC:
            //avisar a kernel
        break;
        case DUMP_MEMORY:
        case EXIT:
            //avisar a kernel
            //esperar nuevo dispatch
        break;
        default:
            log_error(cpu_log, "Instruccion desconocida");
        break;
    }

}

void chequear_interrupcion(){
    log_debug(cpu_log, "Chequeando si hay interrupciones para pid %d", PID);
    bool interrupcion = false;
    if(interrupcion) {
        
    }
    else {
        ciclo_instruccion();
    }
}