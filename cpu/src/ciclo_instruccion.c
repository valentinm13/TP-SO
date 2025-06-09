#include "../headers/ciclo_instruccion.h"

void ciclo_instruccion(){
    if(!ocupado)
        return;

    t_buffer* instruccion_serializada = fetch();
    t_instruccion* instruccion = decode(instruccion_serializada);
    ejecutar_instruccion(instruccion);
    chequear_interrupcion();
}

t_buffer* fetch(){
    // traer instruccion de memoria
    log_debug(cpu_log, "Traer instruccion para PID %d PC %d", PID, PC);
    t_buffer* instruccion_serializada = traer_instruccion();
    return instruccion_serializada;
}

t_instruccion* decode(t_buffer* buffer){
    t_instruccion* instruccion = malloc(sizeof(t_instruccion));
    if(instruccion<0)
        log_error(cpu_log, "No se pudo instanciar la instruccion");
    instruccion->parametros = list_create();

    log_debug(cpu_log, "Decodifico instruccion");
    char* codigo = buffer_read_string(buffer);

    log_debug(cpu_log, "Recibido codigo de instruccion %s", codigo);

    if (string_equals_ignore_case("NOOP", codigo))
        instruccion->codigo = NOOP;

    else if(string_equals_ignore_case("WRITE", codigo)){
        instruccion->codigo = WRITE;

        char* direccion = buffer_read_string(buffer);
        log_debug(cpu_log, "Recibido parametro direccion %s", direccion);
        list_add(instruccion->parametros, direccion);

        char* datos = buffer_read_string(buffer);
        log_debug(cpu_log, "Recibido parametro datos %s", datos);
        list_add(instruccion->parametros, datos);
    }

    else if(string_equals_ignore_case("READ", codigo)){
        instruccion->codigo = READ;

        char* direccion = buffer_read_string(buffer);
        log_debug(cpu_log, "Recibido parametro direccion %s", direccion);
        list_add(instruccion->parametros, direccion);
        
        char* tamano_string = buffer_read_string(buffer);
        u_int32_t tamano = atoi(tamano_string);
        u_int32_t* tamanoptr = &tamano;
        log_debug(cpu_log, "Recibido parametro tamano %d (%s)", tamano, tamano_string);
        list_add(instruccion->parametros, tamanoptr);
    }

    else if(string_equals_ignore_case("GOTO", codigo)){
        instruccion->codigo = GOTO;

        char* pc_string = buffer_read_string(buffer);
        u_int32_t _pc = atoi(pc_string);
        u_int32_t* pcptr = &_pc;
        log_debug(cpu_log, "Recibido parametro pc %d (%s)", _pc, pc_string);
        list_add(instruccion->parametros, pcptr);
    }

    else if(string_equals_ignore_case("IO", codigo)){
        instruccion->codigo = IO;

        char* dispositivo = buffer_read_string(buffer);
        log_debug(cpu_log, "Recibido parametro dispositivo %s", dispositivo);
        list_add(instruccion->parametros, dispositivo);
        
        char* tiempo_string = buffer_read_string(buffer);
        u_int32_t tiempo = atoi(tiempo_string);
        u_int32_t* tiempoptr = &tiempo;
        log_debug(cpu_log, "Recibido parametro tiempo %d (%s)", tiempo, tiempo_string);
        list_add(instruccion->parametros, tiempoptr);
    }

    else if(string_equals_ignore_case("INIT_PROC", codigo)){
        instruccion->codigo = INIT_PROC;

        char* archivo = buffer_read_string(buffer);
        log_debug(cpu_log, "Recibido parametro archivo %s", archivo);
        list_add(instruccion->parametros, archivo);
        
        char* tamano_string = buffer_read_string(buffer);
        u_int32_t tamano = atoi(tamano_string);
        u_int32_t* tamanoptr = &tamano;
        log_debug(cpu_log, "Recibido parametro tamano %d (%s)", tamano, tamano_string);
        list_add(instruccion->parametros, tamanoptr);
    }

    else if(string_equals_ignore_case("DUMP_MEMORY", codigo))
        instruccion->codigo = DUMP_MEMORY;
    else if(string_equals_ignore_case("EXIT", codigo))
        instruccion->codigo = EXIT;
    else 
        log_error(cpu_log, "Codigo de instruccion no reconocido %s", codigo);

    return instruccion;
}

void ejecutar_instruccion(t_instruccion* instruccion) {
    log_debug(cpu_log, "Ejecutando instruccion %d", instruccion->codigo);
    switch (instruccion->codigo) {
        case NOOP:
            log_debug(cpu_log, "Se ejecuta instruccion NOOP");
            free(instruccion);
            PC++;
        break;
        case READ:
            log_debug(cpu_log, "Se ejecuta instruccion READ");

            free(instruccion);
            PC++;
        break;
        case WRITE:
            log_debug(cpu_log, "Se ejecuta instruccion WRITE");
            free(instruccion);
            PC++;
        break;
        case GOTO:
            log_debug(cpu_log, "Se ejecuta instruccion GOTO");
            PC = *(uint32_t*)list_get(instruccion->parametros, 0);
            PC++;
        break;
        case IO:
            log_debug(cpu_log, "Se ejecuta instruccion IO");
            free(instruccion);
            //avisar a kernel
            PC++;
        break;
        case INIT_PROC:
            log_debug(cpu_log, "Se ejecuta instruccion INIT_PROC");
            free(instruccion);
            //avisar a kernel
            PC++;
        break;
        case DUMP_MEMORY:
            log_debug(cpu_log, "Se ejecuta instruccion DUMP_MEMORY");
            enviar_syscall_DUMP_MEMORY(PC, fd_memoria);
            free(instruccion);
        break;
        case EXIT:
            log_debug(cpu_log, "Se ejecuta instruccion EXIT");
            free(instruccion);
            enviar_syscall_EXIT(fd_dispatch);
            ocupado = false;
        break;
        default:
            log_error(cpu_log, "Instruccion desconocida");
            free(instruccion);
        break;
    }
}

void chequear_interrupcion(){
    log_debug(cpu_log, "Chequeando si hay interrupciones para pid %d", PID);
    bool interrupcion = false;
    if(interrupcion) {
        log_debug(cpu_log, "INTERRUPCION");
    }
    else {
        ciclo_instruccion();
    }
}