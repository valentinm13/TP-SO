#include <utils/headers/estructuras.h>

/**************************** HANDSHAKE + ID ****************************/

bool realizar_handshake_id(int fd_cliente,char* identificador,op_code op_code,t_log* log, char* nombre_puerto){
    enviar_handshake_id(fd_cliente,identificador,op_code);
    return recibir_respuesta_handshake(fd_cliente,log,nombre_puerto);
}


void enviar_handshake_id(int fd_cliente,char* identificador,op_code op_code){
    t_paquete* paquete = crear_handshake_id(identificador,op_code);
    enviar_paquete(paquete,fd_cliente);
}

t_paquete* crear_handshake_id(char* identificador,op_code op_code){
    t_paquete * paquete = crear_paquete(op_code);
    buffer_add_string(paquete->buffer,identificador);
    return paquete;
}
// Para el servidor
char* recibir_handshake_id(int fd_cliente, op_code codigo, t_log* log){ // Falta evaluar si el id esta repetido. Deberia pasarle una lista con los IDs registrados.
    op_code respuesta_error = ERROR;
    op_code respuesta_ok = OK;
    if(recibir_operacion(fd_cliente) == codigo){
        t_buffer* buffer = recibir_buffer(fd_cliente);
        char* identificador = buffer_read_string(buffer);
        eliminar_buffer(buffer);
        if(identificador != NULL){ 
            log_debug(log,"El handshake ha sido exitoso. Se ha recibido la conexion en fd[%d] con el id: [%s].",fd_cliente, identificador);
            send(fd_cliente,&respuesta_ok,sizeof(op_code),0);
            return identificador;   
        }
        else{
	        log_error(log,"¡El handshake ha fracasado! No se ha enviador el identificador. Desconectando de cliente fd[%d]...",fd_cliente);
            send(fd_cliente,&respuesta_error, sizeof(op_code), 0);
            liberar_conexion(fd_cliente);
            return NULL;
        }
    }
    else{
        log_error(log,"¡El handshake ha fracasado! OP_CODE incorrecto. Desconectando de cliente fd[%d]...",fd_cliente);
        send(fd_cliente,&respuesta_error, sizeof(op_code), 0);
        liberar_conexion(fd_cliente);
        return NULL;
    }
}


/******************************* HANDSHAKE ******************************/

bool recibir_respuesta_handshake(int fd_cliente,t_log* log, char* nombre_puerto){
    op_code respuesta;
    recv(fd_cliente,&respuesta,sizeof(op_code),MSG_WAITALL);
    if(respuesta == OK){
        log_debug(log,"La conexion con %s ha sido exitosa.",nombre_puerto);
        return true;
    }
    else{
        log_error(log,"La conexion con %s ha fracasado. Desconectando de servidor ...",nombre_puerto);
        liberar_conexion(fd_cliente);
        return false;
    }
}





