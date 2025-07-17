#include <utils/headers/handshake.h>

/**************************** HANDSHAKE + ID ****************************/

bool realizar_handshake_id(int fd,char* identificador,op_code op_code,t_log* log, char* nombre_modulo){
    enviar_handshake_id(fd,identificador,op_code);
    return recibir_respuesta_handshake(fd,log,nombre_modulo);
}

void enviar_handshake_id(int fd,char* identificador,op_code op_code){
    t_paquete* paquete = crear_handshake_id(identificador,op_code);
    enviar_paquete(paquete,fd);
}

t_paquete* crear_handshake_id(char* identificador,op_code op_code){
    t_paquete * paquete = crear_paquete(op_code);
    buffer_add_string(paquete->buffer,identificador);
    return paquete;
}

// Para el servidor
char* recibir_handshake_id(int fd, op_code codigo, t_log* log, char* nombre_modulo){ // Falta evaluar si el id esta repetido. Deberia pasarle una lista con los IDs registrados.
    if(recibir_operacion(fd) == codigo){
        t_buffer* buffer = recibir_buffer(fd);
        char* identificador = buffer_read_string(buffer);
        eliminar_buffer(buffer);
        if(identificador != NULL){ 
            enviar_respuesta_handshake_ok(log,fd,nombre_modulo);
            return identificador;   
        }
        else{
	        log_error(log,"¡El handshake no se pudo completar! No se ha enviado el identificador en el fd:%d", fd);
            enviar_respuesta_handshake_error(log,fd);
            return NULL;
        }
    }
    else{
        enviar_respuesta_handshake_error(log,fd);
        return NULL;
    }
}

/******************************* HANDSHAKE ******************************/

// Libera la conexion en caso de error.
bool recibir_respuesta_handshake(int fd,t_log* log, char* nombre_modulo){
    op_code respuesta;
    recv(fd,&respuesta,sizeof(op_code),MSG_WAITALL);
    if(respuesta == OK){
        log_debug(log,"La conexion con %s en el fd:%d ha sido exitosa.",nombre_modulo,fd);
        return true;
    }
    else{
        log_error(log,"La conexion con %s en el fd:%d ha fracasado. Desconectando de servidor ...",nombre_modulo,fd);
        liberar_conexion(fd);
        return false;
    }
}

bool realizar_handshake(int fd,op_code cod_op,t_log* log, char* nombre_modulo){
    send(fd,&cod_op,sizeof(op_code),0);
    return recibir_respuesta_handshake(fd,log,nombre_modulo);

}

void enviar_respuesta_handshake_ok(t_log* log, int fd, char* nombre_modulo){
    op_code respuesta_ok = OK;
    log_debug(log,"El handshake con %s ha sido exitoso en el fd:%d.",nombre_modulo, fd); 
    send(fd,&respuesta_ok,sizeof(op_code),0);
}

void enviar_respuesta_handshake_error(t_log* log, int fd){
    op_code respuesta_error = ERROR;
    log_debug(log,"¡El handshake ha fracasado!.Desconectando de cliente fd:%d...", fd); 
    send(fd,&respuesta_error,sizeof(op_code),0);
    liberar_conexion(fd);
}

/**************** HANDSHAKE CPU-MEMORIA ****************/

bool realizar_handshake_cpu_memoria(int fd,char* nombre_modulo, t_log* log,uint32_t* tam_pagina,uint32_t* cant_niveles,uint32_t* cant_entradas_tabla){
    if(realizar_handshake(fd,HANDSHAKE_CPU_MEMORIA,log,nombre_modulo)){
        handshake_cpu_memoria* handshake = recibir_handshake_cpu_memoria(fd);
        *tam_pagina = handshake->tam_pagina;
        *cant_niveles = handshake->cant_niveles;
        *cant_entradas_tabla = handshake->cant_entradas_tabla;
        log_trace(log,"Se recibieron correctamente de Memoria[fd:%d] -> Tamanio de pagina:%d - Cant_Niveles:%d - Cant_Entradas_Tabla:%d",
            fd, *tam_pagina, *cant_niveles, *cant_entradas_tabla);
        free(handshake);
        return true;
    }
    return false;
}

handshake_cpu_memoria* recibir_handshake_cpu_memoria(int fd){
    t_buffer* buffer = recibir_buffer(fd);
    handshake_cpu_memoria* handshake = malloc(sizeof(handshake_cpu_memoria));
    handshake->tam_pagina = buffer_read_uint32(buffer);
    handshake->cant_niveles = buffer_read_uint32(buffer);
    handshake->cant_entradas_tabla = buffer_read_uint32(buffer);
    eliminar_buffer(buffer);
    return handshake;    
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