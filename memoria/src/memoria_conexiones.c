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

void atender_CPU(int fd_cliente){
    while(1){
        int cop_op = recibir_operacion(fd_cliente);
        switch (cop_op){
            /********** ACA VAN TODAS LAS OPERACIONES PARA CPU ************/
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
            case SOLICITUD_NUEVO_PROCESO:
                log_error(memoria_log,"El cliente Kernel con el fd : %d solicita crear un nuevo proceso",fd_cliente);
                recibir_proceso(fd_cliente);
                break;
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

void recibir_proceso (int fd_cliente) {
	int size;
	int desplazamiento = 0;
	void * buffer;
	// t_list* valores = list_create();

	buffer = recibir_buffer(&size, fd_cliente);
    int pid = 0;
    memcpy(&pid, buffer + desplazamiento, sizeof(int));
    desplazamiento+=sizeof(int);
    log_info(memoria_log, "Recibido proceso con PID %d", pid);
	
    int tamanio_proceso = 0;
    memcpy(&tamanio_proceso, buffer + desplazamiento, sizeof(int));
	+=sizeof(int);
    log_info(memoria_log, "Recibido proceso con PID %d, tamanio %d", pid, tamanio_proceso);

    if(memoria_disponible() < tamanio_proceso) {
        log_info(memoria_log, "No hay suficiente memoria para almacenar PID %d. Memoria actual: %d", pid, memoria_disponible());
    }

    log_info(memoria_log, "Deserializo el resto del proceso ... TO BE CONTINUED BRO");

	free(buffer);
	return valores;
}