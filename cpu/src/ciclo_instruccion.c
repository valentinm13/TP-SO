#include "../headers/cpu_conexiones.h"
#include "../headers/cpu_gestor.h"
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

    log_debug(cpu_log, "Decodifico instruccion");

    cod_instruccion codigo = buffer_read_uint32(buffer);
    log_debug(cpu_log, "Recibido codigo de instruccion %d", codigo);
    instruccion->codigo = codigo;
    instruccion->parametros = list_create();
    switch(codigo){
        case READ:{
            uint32_t* parametro1 = malloc(sizeof(uint32_t));
            *parametro1 = buffer_read_uint32(buffer);
            log_debug(cpu_log, "Se recibio parametro1 = %d", *parametro1);

            uint32_t* parametro2 = malloc(sizeof(uint32_t));
            *parametro2 = buffer_read_uint32(buffer);
            log_debug(cpu_log, "Se recibio parametro2 = %d", *parametro2);

            list_add(instruccion->parametros, parametro1);
            list_add(instruccion->parametros, parametro2);
        }
        break;
        case WRITE:{
            uint32_t* parametro1 = malloc(sizeof(uint32_t));
            *parametro1 = buffer_read_uint32(buffer);
            log_debug(cpu_log, "Se recibio parametro1 = %d", *parametro1);
            
            char* parametro2 = buffer_read_string(buffer);
            log_debug(cpu_log, "Se recibio parametro2 = %s", parametro2);

            list_add(instruccion->parametros, parametro1);
            list_add(instruccion->parametros, parametro2);
        }
        break;
        case GOTO:{
            uint32_t* parametro = malloc(sizeof(uint32_t));
            *parametro = buffer_read_uint32(buffer);
            log_debug(cpu_log, "Se recibio parametro1 = %d", *parametro);
            list_add(instruccion->parametros, parametro);
            }
        break;
        case IO:{
            char* parametro1 = buffer_read_string(buffer);
            log_debug(cpu_log, "Se recibio parametro1 = %s", parametro1);

            uint32_t* parametro2 = malloc(sizeof(uint32_t));
            *parametro2 = buffer_read_uint32(buffer);
            log_debug(cpu_log, "Se recibio parametro2 = %d", *parametro2);

            list_add(instruccion->parametros, parametro1);
            list_add(instruccion->parametros, parametro2);
            }
        break;
        case INIT_PROC:{
            char* parametro1 = buffer_read_string(buffer);
            log_debug(cpu_log, "Se recibio parametro1 = %s", parametro1);

            uint32_t* parametro2 = malloc(sizeof(uint32_t));
            *parametro2 = buffer_read_uint32(buffer);
            log_debug(cpu_log, "Se recibio parametro2 = %d", *parametro2);

            list_add(instruccion->parametros, parametro1);
            list_add(instruccion->parametros, parametro2);
            }
        break;
        default:{
            log_debug(cpu_log, "Instruccion sin parametros");
            }
        break;
    }
    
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
            //enviar_syscall_DUMP_MEMORY()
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