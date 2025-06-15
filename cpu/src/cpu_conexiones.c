#include "../headers/cpu_conexiones.h"

void iniciar_conexiones(){
    conectar_a_kernel();
    conectar_a_memoria();
    sleep(200000);// Solo para probar y no se termine el programa.
}

/**************************** CONEXION A KERNEL **********************************/

void conectar_a_kernel(){
    fd_interrupt = crear_conexion(IP_KERNEL,PUERTO_KERNEL_INTERRUPT,cpu_log);
    fd_dispatch = crear_conexion(IP_KERNEL, PUERTO_KERNEL_DISPATCH,cpu_log);
    if(fd_interrupt >=0 && fd_dispatch >=0){
        if(realizar_handshake_kernel(fd_dispatch,fd_interrupt)){ 
           atender_conexiones_kernel(fd_dispatch,fd_interrupt);  
        }
    }
    else{
        liberar_conexion(fd_dispatch);
        liberar_conexion(fd_interrupt);
    }
}

bool realizar_handshake_kernel(int fd_dispatch, int fd_interrupt){
    bool respuesta1 = realizar_handshake_id(fd_dispatch,identificador,HANDSHAKE_CPU_KERNEL_DISPATCH,cpu_log,"CPU-KERNEL_DISPATCH"); 
    bool respuesta2 = realizar_handshake_id(fd_interrupt,identificador,HANDSHAKE_CPU_KERNEL_INTERRUPT,cpu_log,"CPU-KERNEL_INTERRUPT");
    if(respuesta1 && respuesta2){
        log_debug(cpu_log,"El handshake de Kernel-Interrupt[fd:%d] y Kernel-Dispatch[fd:%d] se ha completado con exito.",fd_interrupt,fd_dispatch);
        return true;
    }
    if(respuesta1){
         liberar_conexion(fd_dispatch);
    }
    else{
        liberar_conexion(fd_interrupt);
    }
    log_debug(cpu_log,"El handshake de Kernel-Interrupt y Kernel-Dispatch ha fracasado.");
    return false;
}

void atender_conexiones_kernel(int fd_dispatch, int fd_interrupt) {
    pthread_t hilo_dispatch, hilo_interrupt;

    int* fd_dispatch_ptr = malloc(sizeof(int));
    *fd_dispatch_ptr = fd_dispatch;

    int* fd_interrupt_ptr = malloc(sizeof(int));
    *fd_interrupt_ptr = fd_interrupt;

    pthread_create(&hilo_interrupt, NULL, (void*)atender_interrupt, (void*)fd_interrupt_ptr);
    pthread_detach(hilo_interrupt);

    pthread_create(&hilo_dispatch, NULL, (void*)atender_dispatch, (void*)fd_dispatch_ptr);
    pthread_detach(hilo_dispatch);
}

void* atender_dispatch(void* arg) {
    int fd = *(int*)arg;
    free(arg);

    while (1) {
        log_debug(cpu_log, "Esperando proceso por dispatch");
        int codigo = recibir_operacion(fd); // Libera la conexion si recibe error.
        switch (codigo) {
            case PROCESO_A_EXEC:
                log_info(cpu_log, "Recibido CPU_KERNEL_DISPATCH por dispatch");
                proceso_a_ejecucion* proceso_a_ejecucion = recibir_proceso_a_ejecucion(fd);
                PID = proceso_a_ejecucion->pid;
                PC = proceso_a_ejecucion->pc;
                log_info(cpu_log, "Recibido de Kernel PID: %d y PC: %d",PID,PC);
                free(proceso_a_ejecucion);
                fetch();
                break;
            case ERROR:
                log_error(cpu_log, "Se desconectó el Kernel (dispatch) en el fd: %d ", fd);
                return NULL;
            default:
                log_warning(cpu_log, "Código desconocido en dispatch: %d", codigo);
        }
    }
}

void* atender_interrupt(void* arg) {
    int fd = *(int*)arg;
    free(arg);

    while (1) {
        int codigo = recibir_operacion(fd); // Libera la conexion si recibe error.
        switch (codigo) {
            case INTERRUPCION:
                log_info(cpu_log, "## Llega interrupcion al puerto Interrupt");
                interrupcion_pendiente = true;
                break;
            case ERROR:
                log_error(cpu_log, "Se desconectó el Kernel (interrupt) en el fd: %d ", fd);
                return NULL;
            default:
                log_warning(cpu_log, "Código desconocido en interrupt: %d", codigo);
                break;
        }
    }
}

/**************************** CONEXION A MEMORIA **********************************/

// Conexion a memoria - PERMANENTE
bool conectar_a_memoria(){
    int fd = crear_conexion(IP_MEMORIA,PUERTO_MEMORIA,cpu_log);
    if (fd<0) {
        log_error(cpu_log, "No se pudo conectar a memoria");
        return false;
    }
    if(!realizar_handshake_cpu_memoria(fd,"Memoria",cpu_log,&tam_pagina,&cant_niveles,&cant_entradas_tabla)) { //TODO &cant_entradas_tabla
        log_error(cpu_log, "No se pudo realizar handshake con Memoria");
        return false;
    }

    fd_memoria = fd;
    return true;
}

t_buffer* traer_instruccion(){
    enviar_solicitud_instruccion(PID, PC, fd_memoria);
    t_buffer* result = recibir_instruccion(fd_memoria);

    if(NULL == result)
        log_error(cpu_log, "Error al intentar obtener solicitud de memoria para PID %d, PC %d",PID, PC);

    return result;
}

uint32_t traer_marco(uint32_t nro_pagina, uint32_t* entradas_nivel){
    enviar_solicitud_de_marco(PID, entradas_nivel, cant_entradas_tabla, fd_memoria);
    uint32_t marco = recibir_marco(fd_memoria);
    log_info(cpu_log, "PID: %d - OBTENER MARCO - Página: %d - Marco: %d", PID, nro_pagina, marco);
    free(entradas_nivel);
    return marco;
}