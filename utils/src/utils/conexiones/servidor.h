#ifndef UTILS_CONEXIONES_SERVIDOR_H_
#define UTILS_CONEXIONES_SERVIDOR_H_

#include<utils/errores/error_extensions.h>
#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<unistd.h>
#include<netdb.h>
#include<string.h>

/**
* @brief Inicializa un servidor.
* @param puerto Puerto del servidor donde asociar el socket.
* @return File Descriptor para el socket del servidor inicializado. 
En caso de error devuelve -1
*/
int iniciar_servidor(char*  puerto);

int esperar_cliente(int socket_servidor);
#endif
