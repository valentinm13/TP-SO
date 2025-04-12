#ifndef UTILS_CONEXIONES_CLIENTE_H_
#define UTILS_CONEXIONES_CLIENTE_H_

#include<utils/errores/error_extensions.h>
#include<utils/conexiones/paquete.h>
#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<unistd.h>
#include<netdb.h>
#include<string.h>

int conectar_a_servidor(char *ip, char* puerto);
void enviar_paquete(t_paquete* paquete, int socket_cliente);
void liberar_conexion(int socket_cliente);
#endif