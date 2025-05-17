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
char* recibir_handshake_id(int fd_cliente, op_code codigo, t_log* log, char* nombre_puerto){ // Falta evaluar si el id esta repetido. Deberia pasarle una lista con los IDs registrados.
    if(recibir_operacion(fd_cliente) == codigo){
        t_buffer* buffer = recibir_buffer(fd_cliente);
        char* identificador = buffer_read_string(buffer);
        eliminar_buffer(buffer);
        if(identificador != NULL){ 
            enviar_respuesta_handshake_ok(log,fd_cliente,nombre_puerto);
            return identificador;   
        }
        else{
	        log_error(log,"¡El handshake no se pudo completar! No se ha enviado el identificador en el fd:%d", fd_cliente);
            enviar_respuesta_handshake_error(log,fd_cliente);
            return NULL;
        }
    }
    else{
        enviar_respuesta_handshake_error(log,fd_cliente);
        return NULL;
    }
}


/******************************* HANDSHAKE ******************************/


// Libera la conexion en caso de error.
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

bool realizar_handshake(int fd_cliente,op_code cod_op,t_log* log, char* nombre_puerto){
    send(fd_cliente,&cod_op,sizeof(op_code),0);
    return recibir_respuesta_handshake(fd_cliente,log,nombre_puerto);

}

void enviar_respuesta_handshake_ok(t_log* log, int fd_cliente, char* nombre_puerto){
    op_code respuesta_ok = OK;
    log_debug(log,"El handshake con %s ha sido exitoso en el fd:%d.",nombre_puerto, fd_cliente); 
    send(fd_cliente,&respuesta_ok,sizeof(op_code),0);
}

void enviar_respuesta_handshake_error(t_log* log, int fd_cliente){
    op_code respuesta_error = ERROR;
    log_debug(log,"¡El handshake ha fracasado!.Desconectando de cliente fd:%d...", fd_cliente); 
    send(fd_cliente,&respuesta_error,sizeof(op_code),0);
    liberar_conexion(fd_cliente);
}

void enviar_respuesta_ok(int fd_cliente){
    op_code respuesta_ok = OK;
    send(fd_cliente,&respuesta_ok,sizeof(op_code),0);
}

void enviar_respuesta_error(int fd_cliente){
    op_code respuesta_error = ERROR;
    send(fd_cliente,&respuesta_error,sizeof(op_code),0);
    liberar_conexion(fd_cliente);
}

bool recibir_respuesta_ok(int fd_cliente){
    op_code respuesta;
    recv(fd_cliente,&respuesta,sizeof(op_code),MSG_WAITALL);
    if(respuesta == OK){
        return true;
    }
    return false;
}

/******************************** SOLICITUD IO ***************************/

t_paquete* crear_solicitud_io(uint32_t pid, uint32_t tiempo){
    t_paquete * paquete = crear_paquete(SOLICITUD_IO);
    solicitud_io solicitud_io;
    solicitud_io.pid = pid;
    solicitud_io.tiempo = tiempo;
    buffer_add_uint32(paquete->buffer,solicitud_io.pid);
    buffer_add_uint32(paquete->buffer,solicitud_io.tiempo);
    return paquete;
}

void enviar_solicitud_io(uint32_t pid,uint32_t tiempo, int fd_cliente){
    t_paquete* paquete = crear_solicitud_io(pid,tiempo);
    enviar_paquete(paquete,fd_cliente);
}

solicitud_io recibir_solicitud_io(int fd_cliente){
    t_buffer* buffer = recibir_buffer(fd_cliente);
    solicitud_io solicitud_io;
    solicitud_io.pid = buffer_read_uint32(buffer);
    solicitud_io.tiempo = buffer_read_uint32(buffer);
    eliminar_buffer(buffer);
    return solicitud_io;
}

t_paquete* crear_finalizacion_io(uint32_t pid){
    t_paquete * paquete = crear_paquete(FINALIZACION_IO);
    buffer_add_uint32(paquete->buffer,pid);
    return paquete;
}

void enviar_finalizacion_io(uint32_t pid,int fd_cliente){
    t_paquete* paquete = crear_finalizacion_io(pid);
    enviar_paquete(paquete,fd_cliente);
}

uint32_t recibir_finalizacion_io(int fd_cliente){
    t_buffer* buffer = recibir_buffer(fd_cliente);
    uint32_t pid = buffer_read_uint32(buffer);
    eliminar_buffer(buffer);
    return pid;
}

t_paquete* crear_solicitud_proceso_memoria(uint32_t pid, uint32_t tamanio, char* fileName){
    t_paquete * paquete = crear_paquete(SOLICITUD_NUEVO_PROCESO);
    buffer_add_uint32(paquete->buffer, pid);
    buffer_add_uint32(paquete->buffer, tamanio);
    buffer_add_string(paquete->buffer, fileName);
    return paquete;
}

t_paquete* crear_solicitud_finalizar_proceso_memoria(uint32_t pid){
    t_paquete * paquete = crear_paquete(SOLICITUD_FINALIZAR_PROCESO);
    buffer_add_uint32(paquete->buffer, pid);
    return paquete;
}

kernel_dispatch* recibir_dispatch(int fd_cliente){
    t_buffer* buffer = recibir_buffer(fd_cliente);
    
    kernel_dispatch* result = malloc(sizeof(kernel_dispatch));
    
    uint32_t pid = buffer_read_uint32(buffer);
    uint32_t pc = buffer_read_uint32(buffer);

    result->pid = pid;
    result->pc = pc;
    return result;
}

void enviar_dispatch(int fd_cliente, int pid, int pc){
    t_paquete* paquete = crear_paquete(CPU_KERNEL_DISPATCH);
    buffer_add_uint32(paquete->buffer, pid);
    buffer_add_uint32(paquete->buffer, pc);
    enviar_paquete(paquete, fd_cliente);
}