#include "../headers/cpu_conexiones.h"

void iniciar_conexiones(){
    conectar_a_kernel();
    fd_memoria = conectar_a_memoria();
     
    int pc = 2;
    int pid = 1;
    t_paquete* paquete = crear_solicitud_memoria(pid, pc);
    
    enviar_paquete (paquete, fd_memoria);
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
        int codigo = recibir_operacion(fd); // Libera la conexion si recibe error.
        log_debug(cpu_log,"El codigo por dispatch recibido es : %d",codigo);
        switch (codigo) {
            case SOLICITUD_CPU: // Ejemplo.
                log_info(cpu_log, "Recibido CPU_KERNEL_DISPATCH por dispatch");
              solicitud_cpu* solicitud = recibir_solicitud_cpu(fd);
                PID = solicitud->pid;
                PC = solicitud->pc;
                log_info(cpu_log, "Recibido de Kernel PID: %d y PC: %d",PID,PC);
                enviar_respuesta_ok(fd);
                 //kernel_dispatch* dispatch = recibir_dispatch(fd);
                // PID = dispatch->pid;
                 // PC = dispatch->pc;
                // free(dispatch);
               // ciclo_instruccion();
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
            // case INTERRUPCION: // Ejemplo.
            //     log_info(cpu_log, "Recibida interrupción");
            //     // marcar que debe interrumpirse
            case ERROR:
                log_error(cpu_log, "Se desconectó el Kernel (interrupt) en el fd: %d ", fd);
                return NULL;
            default:
                log_warning(cpu_log, "Código desconocido en interrupt: %d", codigo);
                break;
        }
    }
}

void realizar_solicitud_cpu(int fd_cliente){
    solicitud_cpu* solicitud_cpu = recibir_solicitud_cpu(fd_cliente);
    log_info(cpu_log,"## PID: <%d> -  ## PC : <%d>.",solicitud_cpu->pid,solicitud_cpu->pc);
    usleep(solicitud_cpu->pc);    
//    enviar_finalizacion_cpu(solicitud_cpu.pid,fd_cliente);
}


/**************************** CONEXION A MEMORIA **********************************/

// Conexion a memoria - PERMANENTE

int conectar_a_memoria(){
    int fd= crear_conexion(IP_MEMORIA,PUERTO_MEMORIA,cpu_log);
    if(fd>= 0){
        if(realizar_handshake(fd,HANDSHAKE_CPU_MEMORIA,cpu_log,"Memoria")){
            return fd;
            }
        }
    return -1;
}
