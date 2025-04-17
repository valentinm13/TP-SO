#include "../headers/kernel_conexiones.h"

void iniciar_conexiones(){
    iniciar_servidor_en_hilo(PUERTO_ESCUCHA_IO, kernel_log, "IO", manejar_cliente_io);
    iniciar_servidor_en_hilo(PUERTO_ESCUCHA_DISPATCH, kernel_log, "CPU_DISPATCH", manejar_cliente_cpu_dispatch);
    iniciar_servidor_en_hilo(PUERTO_ESCUCHA_INTERRUPT, kernel_log, "CPU_INTERRUPT", manejar_cliente_cpu_interrupt);
    sleep(200000); // Solo para probar y no se termine el programa.
}


void* manejar_cliente_io(void* arg) {
    int* fd = (int*)arg;
    log_debug(kernel_log,"Atendiendo cliente fd[%d]", *fd);
    char* identificador = recibir_handshake_id(*fd, HANDSHAKE_IO_KERNEL,kernel_log); 
    if(identificador != NULL){ 
        atender_io(*fd); 
    };
    
    free(fd);
    return NULL;
}

void atender_io(int fd_cliente){
    bool control_key = 1;
    while(control_key){
        int cop_op = recibir_operacion(fd_cliente);
        switch (cop_op){
            case FINALIZACION_IO:
                log_info(kernel_log,"Ha sido finalizada la IO solicita al fd: %d",fd_cliente);
                break;
            case ERROR:
                log_error(kernel_log,"El cliente fd[%d] se ha desconectado ....",fd_cliente);
                control_key = 0;
                break;
            default:
                log_warning(kernel_log,"Operacion desconocida.Enviada por el fd: %d",fd_cliente);
                break;
        }
    }
}

void* manejar_cliente_cpu_dispatch(void* arg) {
    int* fd = (int*)arg;
    log_debug(kernel_log, "Atendiendo cliente CPU_DISPATCH fd[%d]", *fd);

    char* identificador = recibir_handshake_id(*fd, HANDSHAKE_CPU_KERNEL_DISPATCH, kernel_log);

    if (identificador != NULL) {
        log_debug(kernel_log, "CPU_DISPATCH identificada como: %s", identificador);

        // Guardar el fd en alguna estructura si hace falta
        // dictionary_put(cpu_dispatch, identificador, fd);

        atender_cpu_dispatch(*fd, identificador);
        free(identificador);
    }

    free(fd);
    return NULL;
}



void atender_cpu_dispatch(int fd_cliente, char* id_cpu) {
    bool activo = true;
    while (activo) {
        int cop_op = recibir_operacion(fd_cliente);
        switch (cop_op) {
            // case NUEVO_PROCESO: // Ejemplo.
            //     log_info(kernel_log, "Dispatch de CPU[%s] recibió NUEVO_PROCESO", id_cpu);
            //     // ejecutar_proceso(fd_cliente);
            //     break;
            case ERROR:
                log_error(kernel_log, "Desconexión de CPU_DISPATCH [%s]", id_cpu);
                activo = false;
                break;
            default:
                log_warning(kernel_log, "Código desconocido por dispatch [%s]: %d", id_cpu, cop_op);
                break;
        }
    }
}

void* manejar_cliente_cpu_interrupt(void* arg) {
    int* fd = (int*)arg;
    log_debug(kernel_log, "Atendiendo cliente CPU_INTERRUPT fd[%d]", *fd);

    char* identificador = recibir_handshake_id(*fd, HANDSHAKE_CPU_KERNEL_INTERRUPT, kernel_log);

    if (identificador != NULL) {
        log_debug(kernel_log, "CPU_INTERRUPT identificada como: %s", identificador);

        // Guardar el fd si querés
        // dictionary_put(cpu_interrupt, identificador, fd);

        atender_cpu_interrupt(*fd, identificador);
        free(identificador);
    }

    free(fd);
    return NULL;
}

void atender_cpu_interrupt(int fd_cliente, char* id_cpu) {
    bool activo = true;
    while (activo) {
        int cop_op = recibir_operacion(fd_cliente);
        switch (cop_op) {
            // case INTERRUPCION: Ejemplo.
            //     log_info(kernel_log, "CPU_INTERRUPT [%s] recibió señal de interrupción", id_cpu);
            //     // manejar interrupcion
            //     break;
            case ERROR:
                log_error(kernel_log, "Desconexión de CPU_INTERRUPT [%s]", id_cpu);
                activo = false;
                break;
            default:
                log_warning(kernel_log, "Código desconocido por interrupt [%s]: %d", id_cpu, cop_op);
                break;
        }
    }
}









