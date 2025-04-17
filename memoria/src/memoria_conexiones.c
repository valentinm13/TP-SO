#include "../headers/memoria_conexiones.h"


void* manejar_cliente(void* arg) {
    int* fd = (int*)arg;
    log_debug(memoria_log,"Atendiendo cliente con fd %d", *fd);
    op_code op_code = recibir_handshake(*fd);
    if (op_code == HANDSHAKE_CPU_MEMORIA){
        atender_CPU(*fd);
    }
    if(op_code == HANDSHAKE_KERNEL_MEMORIA){
        atender_kernel(*fd);
    }
    close(*fd);
    free(fd);
    return NULL;
}


void iniciar_conexiones(){
    int fd_escucha = iniciar_servidor(PUERTO_ESCUCHA,memoria_log,"MEMORIA"); // No lo hago en un hilo separado, ya que no creo que tenga que hacer algo despues.
    args_servidor_t *args = malloc(sizeof(args_servidor_t)); // Crear una funcion para crear esta struct.
    args->log = memoria_log;
    args->fd_escucha = fd_escucha;
    args->handler = manejar_cliente;
    aceptar_conexiones_multihilo(args);
}

op_code recibir_handshake(int fd_cliente){
     op_code respuesta_error = ERROR;
     op_code respuesta_ok = OK;
     op_code respuesta = recibir_operacion(fd_cliente);
     if(respuesta == HANDSHAKE_CPU_MEMORIA){
        log_debug(memoria_log,"El handshake con CPU ha sido exitoso en el fd: %d.", fd_cliente); // PUEDO CREAR UNA FUNCION PARA ENVIAR MENSAJE CON ESTADO OK O ERROR
        send(fd_cliente,&respuesta_ok,sizeof(op_code),0);
        return HANDSHAKE_CPU_MEMORIA;
     }
     if(respuesta == HANDSHAKE_KERNEL_MEMORIA){
        log_debug(memoria_log,"El handshake con KERNEL ha sido exitoso en el fd: %d.",fd_cliente);
        send(fd_cliente,&respuesta_ok,sizeof(op_code),0);
        return HANDSHAKE_KERNEL_MEMORIA;
     }
     else{
        log_error(memoria_log,"¡El handshake ha fracasado!.Desconectando de cliente con fd: %d...",fd_cliente);
        send(fd_cliente,&respuesta_error,sizeof(op_code),0);
        return ERROR;
     }
}

void atender_CPU(int fd_cliente){
    bool control_key = 1;
    while(control_key){
        int cop_op = recibir_operacion(fd_cliente);
        switch (cop_op){
            /********** ACA VAN TODAS LAS OPERACIONES PARA CPU ************/
            case ERROR:
                log_error(memoria_log,"El cliente CPU con el fd : %d se ha desconectado ....",fd_cliente);
                control_key = 0;
                break;
            default:
                log_error(memoria_log,"Operacion desconocida.Enviada por CPU en el fd: %d",fd_cliente);
                break;
        }
    }
}

void atender_kernel(int fd_cliente){
    bool control_key = 1;
    while(control_key){
        int cop_op = recibir_operacion(fd_cliente);
        switch (cop_op){
            /********** ACA VAN TODAS LAS OPERACIONES PARA KERNEL ************/
            case ERROR:
                log_error(memoria_log,"El cliente Kernel con el fd : %d se ha desconectado ....",fd_cliente);
                control_key = 0;
                break;
            default:
                log_error(memoria_log,"Operacion desconocida.Enviada por Kernel en el fd: %d",fd_cliente);
                break;
        }
    }
}