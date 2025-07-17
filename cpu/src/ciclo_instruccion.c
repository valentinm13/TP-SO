#include "../headers/ciclo_instruccion.h"

void iniciar_ciclo_instruccion(){
    while(PID != -1) {
        //FETCH
        t_buffer* instruccion_serializada = fetch();

        if(instruccion_serializada == NULL){
            log_error(cpu_log, "No se pudo realizar FETCH. Se aborta ciclo de instruccion.");
            return;
        }
        
        //DECODE & EXECUTE
        decode_execute(instruccion_serializada);

        //CHECK INTERRUPT
        chequear_interrupcion();
    }
}

t_buffer* fetch(){
    log_info(cpu_log, "## PID: %d - FETCH - Program Counter: %d", PID, PC);
    t_buffer* instruccion_serializada = traer_instruccion();
    return instruccion_serializada;
}

void decode_execute(t_buffer* buffer){
    PC++;
    
    char* codigo = buffer_read_string(buffer);
    log_trace(cpu_log, "Recibido codigo de instruccion %s", codigo);

    if (string_equals_ignore_case("NOOP", codigo)){
        free(codigo);
        eliminar_buffer(buffer);
        instruccion_noop();
    }

    else if(string_equals_ignore_case("WRITE", codigo)){
        char* direccion_string = buffer_read_string(buffer);
        uint32_t direccion = atoi(direccion_string);
        log_trace(cpu_log, "Recibido parametro direccion %d (%s)", direccion, direccion_string);

        char* datos = buffer_read_string(buffer);
        log_trace(cpu_log, "Recibido parametro datos %s", datos);
        free(direccion_string);
        free(codigo);
        eliminar_buffer(buffer);

        instruccion_write(direccion, datos);
    }

    else if(string_equals_ignore_case("READ", codigo)){
        char* direccion_string = buffer_read_string(buffer);
        uint32_t direccion = atoi(direccion_string);
        log_trace(cpu_log, "Recibido parametro direccion %d (%s)", direccion, direccion_string);

        char* tamano_string = buffer_read_string(buffer);
        u_int32_t tamano = atoi(tamano_string);
        log_trace(cpu_log, "Recibido parametro tamano %d (%s)", tamano, tamano_string);
        free(tamano_string);
        free(direccion_string);
        free(codigo);
        eliminar_buffer(buffer);

        instruccion_read(direccion, tamano);
    }

    else if(string_equals_ignore_case("GOTO", codigo)){
        char* pc_string = buffer_read_string(buffer);
        u_int32_t nuevo_pc = atoi(pc_string);
        log_trace(cpu_log, "Recibido parametro pc %d (%s)", nuevo_pc, pc_string);
        free(pc_string);
        free(codigo);
        eliminar_buffer(buffer);

        instruccion_goto(nuevo_pc);
    }

    else if(string_equals_ignore_case("IO", codigo)){
        char* dispositivo = buffer_read_string(buffer);
        log_trace(cpu_log, "Recibido parametro dispositivo %s", dispositivo);
        
        char* tiempo_string = buffer_read_string(buffer);
        u_int32_t tiempo = atoi(tiempo_string);
        log_trace(cpu_log, "Recibido parametro tiempo %d (%s)", tiempo, tiempo_string);
        free(tiempo_string);
        free(codigo);
        eliminar_buffer(buffer);
        
        instruccion_io(dispositivo, tiempo);
    }

    else if(string_equals_ignore_case("INIT_PROC", codigo)){
        char* archivo = buffer_read_string(buffer);
        log_trace(cpu_log, "Recibido parametro archivo %s", archivo);
        
        char* tamano_string = buffer_read_string(buffer);
        u_int32_t tamano = atoi(tamano_string);
        log_trace(cpu_log, "Recibido parametro tamano %d (%s)", tamano, tamano_string);
        free(tamano_string);
        free(codigo);
        eliminar_buffer(buffer);
        
        instruccion_init_proc(archivo, tamano);
    }

    else if(string_equals_ignore_case("DUMP_MEMORY", codigo)){
        free(codigo);
        eliminar_buffer(buffer);
        instruccion_dump_memory();
    }
    else if(string_equals_ignore_case("EXIT", codigo)) {
        free(codigo);
        eliminar_buffer(buffer);
        instruccion_exit();
    }
    else{
        log_error(cpu_log, "Codigo de instruccion no reconocido %s", codigo);
        free(codigo);
        eliminar_buffer(buffer);
    }
}

void chequear_interrupcion() {
    pthread_mutex_lock(&mutex_interrupcion);
    log_debug(cpu_log, "Chequeando si hay interrupciones para PID <%d>", PID);

    bool desalojo_por_interrupcion = interrupcion_pendiente && !desalojado_por_syscall;

    if (desalojo_por_interrupcion) {
        notificar_desalojo_interrupcion();
    }
    if (desalojo_por_interrupcion || desalojado_por_syscall) {
        resetear();
    }
    pthread_mutex_unlock(&mutex_interrupcion);
}
