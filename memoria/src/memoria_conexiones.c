#include "../headers/memoria_conexiones.h"

void iniciar_conexiones(){
    int fd_escucha = iniciar_servidor(PUERTO_ESCUCHA, memoria_log, "MEMORIA");
    pthread_t hilo_aceptador;
    if (pthread_create(&hilo_aceptador, NULL, aceptar_conexiones_multihilo,crear_args_servidor(memoria_log, fd_escucha, manejar_cliente)) != 0) {
        log_error(memoria_log, "No se pudo crear el hilo aceptador");
        return;
    }
    pthread_join(hilo_aceptador, NULL);
}

void* manejar_cliente(void* arg) {
    int fd = *(int*)arg;
    free(arg);
    log_debug(memoria_log,"Atendiendo cliente con fd:%d", fd);
    op_code op_code = recibir_handshake_memoria(fd);
    switch (op_code){
        case HANDSHAKE_CPU_MEMORIA:
            atender_CPU(fd);
            break;
        case HANDSHAKE_KERNEL_MEMORIA:
            atender_kernel(fd);
            break;      
        default:
            break;
    }
    return NULL;
}

op_code recibir_handshake_memoria(int fd){
     op_code respuesta = recibir_operacion(fd);
     if(respuesta == HANDSHAKE_CPU_MEMORIA){
        enviar_handshake_cpu_memoria(TAM_PAGINA,CANTIDAD_NIVELES,ENTRADAS_POR_TABLA, fd, memoria_log);
        return HANDSHAKE_CPU_MEMORIA;
     }
     if(respuesta == HANDSHAKE_KERNEL_MEMORIA){
        enviar_respuesta_handshake_ok(memoria_log,fd,"Kernel");
        return HANDSHAKE_KERNEL_MEMORIA;
     }
     else{
        enviar_respuesta_handshake_error(memoria_log,fd);
        return ERROR;
     }
}



