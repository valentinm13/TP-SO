#include "../headers/cpu_conexiones.h"

void recibir_proceso();

void iniciar_conexiones(){
    conectar_a_memoria();
    conectar_a_kernel();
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
    pthread_join(hilo_dispatch, NULL);
}

void* atender_dispatch(void* arg) {
    int fd = *(int*)arg;
    free(arg);

    while (1) {
        log_debug(cpu_log, "Esperando proceso por dispatch");
        int codigo = recibir_operacion(fd);
        switch (codigo) {
            case PROCESO_A_EXEC:
                recibir_proceso();
                iniciar_ciclo_instruccion();
                break;
            case ERROR:
                log_error(cpu_log, "Se desconectó el Kernel (dispatch) en el fd: %d ", fd);
                return NULL;
            default:
                log_warning(cpu_log, "Código desconocido en dispatch: %d", codigo);
                break;
        }
    }
}

void* atender_interrupt(void* arg) {
    int fd = *(int*)arg;
    free(arg);

    while (1) {
        int codigo = recibir_operacion(fd);
        switch (codigo) {
            case INTERRUPCION:
                pthread_mutex_lock(&mutex_interrupcion);
                log_info(cpu_log, "## Llega interrupcion al puerto Interrupt");
                if(PID != -1) interrupcion_pendiente = true;
                pthread_mutex_unlock(&mutex_interrupcion);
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

void notificar_desalojo_interrupcion(){
    log_info(cpu_log, "Desalojo proceso <%d>", PID);
    enviar_desalojo_interrupcion(PID, PC, fd_dispatch);
}

void recibir_proceso(){
    log_debug(cpu_log, "Recibido CPU_KERNEL_DISPATCH por dispatch");
    
    proceso_kernel_cpu* proceso_kernel_cpu = recibir_proceso_a_ejecucion(fd_dispatch);
    PID = proceso_kernel_cpu->pid;
    PC = proceso_kernel_cpu->pc;
    free(proceso_kernel_cpu);

    log_debug(cpu_log, "Recibido de Kernel PID: %d y PC: %d",PID,PC);
}

/**************************** CONEXION A MEMORIA **********************************/

// Conexion a memoria - PERMANENTE
bool conectar_a_memoria(){
    int fd = crear_conexion(IP_MEMORIA,PUERTO_MEMORIA,cpu_log);
    if (fd<0) {
        log_error(cpu_log, "No se pudo conectar a memoria");
        return false;
    }
    if(!realizar_handshake_cpu_memoria(fd,"Memoria",cpu_log,&tam_pagina,&cant_niveles,&cant_entradas_tabla)) {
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
        log_error(cpu_log, "Error al intentar obtener instruccion para PID %d, PC %d",PID, PC);

    return result;
}

uint32_t traer_marco(uint32_t nro_pagina, uint32_t* entradas_nivel){
    enviar_solicitud_de_marco(PID, entradas_nivel, cant_entradas_tabla, fd_memoria);
    uint32_t marco = recibir_marco(fd_memoria);
    log_info(cpu_log, "PID: %d - OBTENER MARCO - Pagina: %d - Marco: %d", PID, nro_pagina, marco);
    free(entradas_nivel);
    return marco;
}

void actualizar_pagina(uint32_t nro_pagina, void* contenido){
    uint32_t frame = get_marco(nro_pagina);
    log_info(cpu_log, "PID: %d - Memory Update - Pagina: %d - Frame: %d", PID, nro_pagina, frame);

    uint32_t direccion_fisica = get_direccion_fisica_marco(frame);
    enviar_actualizacion_pagina(PID,direccion_fisica, tam_pagina, contenido, fd_memoria);

    if(!recibir_respuesta_ok(fd_memoria))
        log_error(cpu_log, "Error al intentar actualizar la pagina %d en memoria.", nro_pagina);
}

void* get_contenido_pagina(uint32_t nro_pagina){
    uint32_t direccion_fisica = get_direccion_fisica_pagina(nro_pagina);
    if(direccion_fisica == -1)
        return NULL;

    enviar_solicitud_contenido_pagina(PID,direccion_fisica, fd_memoria);
    void* contenido = recibir_contenido_pagina(fd_memoria);
    return contenido;
}