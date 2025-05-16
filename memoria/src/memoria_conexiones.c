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
    free(fd);
    return NULL;
}

void iniciar_conexiones(){
    int fd_escucha = iniciar_servidor(PUERTO_ESCUCHA,memoria_log,"MEMORIA"); // No lo hago en un hilo separado, ya que no creo que tenga que hacer algo despues.
    aceptar_conexiones_multihilo(crear_args_servidor(memoria_log,fd_escucha,manejar_cliente));
}

op_code recibir_handshake(int fd_cliente){
     op_code respuesta = recibir_operacion(fd_cliente);
     if(respuesta == HANDSHAKE_CPU_MEMORIA){
        enviar_respuesta_handshake_ok(memoria_log,fd_cliente,"CPU");
        return HANDSHAKE_CPU_MEMORIA;
     }
     if(respuesta == HANDSHAKE_KERNEL_MEMORIA){
        enviar_respuesta_handshake_ok(memoria_log,fd_cliente,"Kernel");
        return HANDSHAKE_KERNEL_MEMORIA;
     }
     else{
        enviar_respuesta_handshake_error(memoria_log,fd_cliente);
        return ERROR;
     }
}

void atender_CPU(int fd_cliente){ //Escucha hasta que recibe algo
    while(1){
        int cop_op = recibir_operacion(fd_cliente); // Esperando
        switch (cop_op){
            /********** ACA VAN TODAS LAS OPERACIONES PARA CPU ************/
            case SOLICITUD_MEMORIA:

                recibir_solicitud_de_instruccion(fd_cliente);
                return;
                break;

            case ERROR:
                log_error(memoria_log,"El cliente CPU con el fd : %d se ha desconectado ....",fd_cliente);
                return;
                break;
            default:
                log_error(memoria_log,"Operacion desconocida.Enviada por CPU en el fd: %d",fd_cliente);
                break;
        }
    }
}

void atender_kernel(int fd_cliente){
    while(1){
        int cop_op = recibir_operacion(fd_cliente);
        switch (cop_op){
            /********** ACA VAN TODAS LAS OPERACIONES PARA KERNEL ************/
            case ERROR:
                log_error(memoria_log,"El cliente Kernel con el fd : %d se ha desconectado ....",fd_cliente);
                return;
                break;
            default:
                log_error(memoria_log,"Operacion desconocida.Enviada por Kernel en el fd: %d",fd_cliente);
                break;
        }
    }
}

void recibir_solicitud_de_instruccion(int fd_cliente){
    log_debug(memoria_log,"CPU pide instrucción");
    solicitud_memoria* solicitud = recibir_solicitud_memoria(fd_cliente);
    log_debug(memoria_log,"Recibida la solicitud PC %d, y PID %d", solicitud->pc, solicitud->pid);


}