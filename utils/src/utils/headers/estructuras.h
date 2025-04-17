#ifndef UTILS_ESTRUCTURAS_H
#define UTILS_ESTRUCTURAS_H


#include "serializacion.h"

/**************************** HANDSHAKE + ID ****************************/
bool realizar_handshake_id(int fd_cliente,char* identificador,op_code op_code,t_log* log, char* nombre_puerto);
void enviar_handshake_id(int fd_cliente,char* identificador,op_code op_code);
t_paquete* crear_handshake_id(char* identificador,op_code op_code);
char* recibir_handshake_id(int fd_cliente, op_code op_code,t_log * log);

/******************************* HANDSHAKE ******************************/
bool recibir_respuesta_handshake(int fd_cliente,t_log* log, char* nombre_puerto);

#endif