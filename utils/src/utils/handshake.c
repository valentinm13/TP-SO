#include <utils/headers/handshake.h>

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

/**************** HANDSHAKE CPU-MEMORIA ****************/

bool realizar_handshake_cpu_memoria(int fd,char* nombre_puerto, t_log* log,uint32_t* tam_pagina,uint32_t* cant_niveles,uint32_t* cant_entradas_tabla){
    if(realizar_handshake(fd,HANDSHAKE_CPU_MEMORIA,log,nombre_puerto)){
        handshake_cpu_memoria* handshake_cpu_memoria = recibir_handshake_cpu_memoria(fd);
        *tam_pagina = handshake_cpu_memoria->tam_pagina;
        *cant_niveles = handshake_cpu_memoria->cant_niveles;
        *cant_entradas_tabla = handshake_cpu_memoria->cant_entradas_tabla;
        log_trace(log,"Se recibieron correctamente de Memoria[fd:%d] -> Tamanio de pagina:%d - Cant_Niveles:%d - Cant_Entradas_Tabla:%d",
            fd, *tam_pagina, *cant_niveles, *cant_entradas_tabla);
        free(handshake_cpu_memoria);
        return true;
    }
    return false;
}

handshake_cpu_memoria* recibir_handshake_cpu_memoria(int fd){
    t_buffer* buffer = recibir_buffer(fd);
    handshake_cpu_memoria* handshake_cpu_memoria = malloc(sizeof(handshake_cpu_memoria));
    handshake_cpu_memoria->tam_pagina = buffer_read_uint32(buffer);
    handshake_cpu_memoria->cant_niveles = buffer_read_uint32(buffer);
    handshake_cpu_memoria->cant_entradas_tabla = buffer_read_uint32(buffer);
    eliminar_buffer(buffer);
    return handshake_cpu_memoria;    
}

t_paquete* crear_handshake_cpu_memoria(uint32_t tam_pagina,uint32_t cant_niveles,uint32_t cant_entradas_tabla){
    t_paquete * paquete = crear_paquete(OK);
    buffer_add_uint32(paquete->buffer, tam_pagina);
    buffer_add_uint32(paquete->buffer, cant_niveles);
    buffer_add_uint32(paquete->buffer, cant_entradas_tabla);
    return paquete;
}

void enviar_handshake_cpu_memoria(uint32_t tam_pagina,uint32_t cant_niveles,uint32_t cant_entradas_tabla,int fd,t_log* log){
    t_paquete* paquete = crear_handshake_cpu_memoria(tam_pagina, cant_niveles, cant_entradas_tabla);
    log_debug(log,"El handshake con CPU ha sido exitoso en el fd:%d.", fd); 
    enviar_paquete(paquete,fd);
}