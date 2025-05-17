#include "../headers/kernel_conexiones.h"

void iniciar_conexiones(){
    iniciar_servidor_en_hilo(PUERTO_ESCUCHA_IO, kernel_log, "IO", manejar_cliente_io);
    iniciar_servidor_en_hilo(PUERTO_ESCUCHA_DISPATCH, kernel_log, "CPU_DISPATCH", manejar_cliente_cpu_dispatch);
    iniciar_servidor_en_hilo(PUERTO_ESCUCHA_INTERRUPT, kernel_log, "CPU_INTERRUPT", manejar_cliente_cpu_interrupt);
    // int fd_memoria = conectar_a_memoria();
    /******** SOLO ES PARA PROBAR LA SOLICITUD DE IO **************/
    // bool control = true; 
    // while (control){
    //     if(!lista_io == NULL){
    //         if(!list_is_empty(lista_io)){
    //             int* fd_io = list_get(lista_io,0);
    //             enviar_solicitud_io(1,7000000,*fd_io);
    //             control = false;
    //         }
    //     }
    // }
    sleep(200000); // Solo para probar y no se termine el programa.
}


void* manejar_cliente_io(void* arg) {
    int* fd = (int*)arg;
    log_debug(kernel_log,"Atendiendo cliente fd[%d]", *fd);
    char* identificador = recibir_handshake_id(*fd, HANDSHAKE_IO_KERNEL,kernel_log,"IO"); 
    if(identificador != NULL){
        log_debug(kernel_log,"IO-%s conectado en el fd:%d.",identificador,*fd);
        if(lista_io == NULL){
            lista_io = list_create();
        } 
        list_add(lista_io,fd);
        atender_io(*fd); 
        
    };
    
    free(fd);
    return NULL;
}

void atender_io(int fd_cliente){
    while(1){
        int cop_op = recibir_operacion(fd_cliente);
        switch (cop_op){
            case FINALIZACION_IO:
                log_info(kernel_log,"Ha sido finalizada la IO solicita al fd: %d",fd_cliente);
                uint32_t pid = recibir_finalizacion_io(fd_cliente);
                log_info(kernel_log,"## (<%d>) finalizó IO y pasa a READY",pid);
                break;
            case ERROR:
                log_error(kernel_log,"El cliente fd[%d] se ha desconectado ....",fd_cliente);
                return;
            default:
                log_warning(kernel_log,"Operacion desconocida.Enviada por el fd: %d",fd_cliente);
                break;
        }
    }
}

void* manejar_cliente_cpu_dispatch(void* arg) {
    int* fd = (int*)arg;
    log_debug(kernel_log, "Atendiendo cliente CPU_DISPATCH fd[%d]", *fd);

    char* identificador = recibir_handshake_id(*fd, HANDSHAKE_CPU_KERNEL_DISPATCH, kernel_log,"CPU-DISPATCH");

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
    while (1) {
        int cop_op = recibir_operacion(fd_cliente);
        switch (cop_op) {
            case SYSCALL_IO:
                //recibir_syscall_IO(); Recibir parametro PID - DISPOSITIVO_IO - Tiempo
                log_info(kernel_log,"## (<PID>) - Bloqueado por IO: <DISPOSITIVO_IO>");
                // fd_io = buscar_io_libre(dispositivo_io)
                //enviar_solicitud_io(pid,tiempo,fd_io)
            case ERROR:
                log_error(kernel_log, "Desconexión de CPU_DISPATCH [%s]", id_cpu);
                return; 
            default:
                log_warning(kernel_log, "Código desconocido por dispatch [%s]: %d", id_cpu, cop_op);
                break;
        }
    }
}

void* manejar_cliente_cpu_interrupt(void* arg) {
    int* fd = (int*)arg;
    log_debug(kernel_log, "Atendiendo cliente CPU_INTERRUPT fd[%d]", *fd);

    char* identificador = recibir_handshake_id(*fd, HANDSHAKE_CPU_KERNEL_INTERRUPT, kernel_log,"CPU-INTERRUPT");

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

    while (1) {
        int cop_op = recibir_operacion(fd_cliente);
        switch (cop_op) {
            // case INTERRUPCION: Ejemplo.
            //     log_info(kernel_log, "CPU_INTERRUPT [%s] recibió señal de interrupción", id_cpu);
            //     // manejar interrupcion
            //     break;
            case ERROR:
                log_error(kernel_log, "Desconexión de CPU_INTERRUPT [%s]", id_cpu);
                return;
            default:
                log_warning(kernel_log, "Código desconocido por interrupt [%s]: %d", id_cpu, cop_op);
                break;
        }
    }
}

/**************************** CONEXION A MEMORIA **********************************/

// Conexion a memoria - EFIMERA
int conectar_a_memoria(){ 
    int fd_memoria = crear_conexion(IP_MEMORIA,PUERTO_MEMORIA,kernel_log);
    if(fd_memoria >= 0){
        if(realizar_handshake(fd_memoria,HANDSHAKE_KERNEL_MEMORIA,kernel_log,"Memoria")){
            return fd_memoria;
        }
    }

    return -1;
}

bool enviar_proceso_a_memoria(t_pcb* p){
    int fd_memoria = conectar_a_memoria();
    if(fd_memoria == -1) {
        log_error(kernel_log, "No se pudo conectar a memoria para enviar el proceso %d", p->pid);
        return false;
    }

    t_paquete* paquete = crear_solicitud_proceso_memoria(p->pid, p->tamanio, p->path_archivo);
    enviar_paquete(paquete, fd_memoria);

    if(recibir_respuesta_ok(fd_memoria)) {
        log_info(kernel_log, "Se pudo agregar a memoria el proceso con pid %d", p->pid);
        liberar_conexion(fd_memoria);
        return true;
    }
    else {
        log_info(kernel_log, "No se pudo agregar a memoria el proceso con pid %d", p->pid);
        liberar_conexion(fd_memoria);
        return false;
    }
}

bool solicitar_eliminar_memoria(t_pcb* proceso){
    int fd_memoria = conectar_a_memoria();
    if(fd_memoria == -1) {
        log_error(kernel_log, "No se pudo conectar a memoria para finalizar el proceso %d", proceso->pid);
        return false;
    }
    
    t_paquete* paquete = crear_solicitud_finalizar_proceso_memoria(proceso->pid);
    enviar_paquete(paquete, fd_memoria);
    if(recibir_respuesta_ok(fd_memoria)) {
        log_info(kernel_log, "Se pudo finalizar el proceso con pid %d", proceso->pid);
        liberar_conexion(fd_memoria);
        return true;
    }

    log_error(kernel_log, "No se pudo finalizar el proceso con pid %d", proceso->pid);
    liberar_conexion(fd_memoria);
    return false;
}