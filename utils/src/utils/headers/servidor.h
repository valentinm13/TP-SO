#ifndef UTILS_CONEXIONES_SERVIDOR_H_
#define UTILS_CONEXIONES_SERVIDOR_H_

#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<unistd.h>
#include<netdb.h>
#include<string.h>
#include <commons/log.h>
#include <pthread.h>

typedef void* (*cliente_handler_fn)(void*);

typedef struct {
    t_log* log;
    int fd_escucha;
    cliente_handler_fn handler;
} args_servidor_t;


int iniciar_servidor(char *puerto, t_log* log, char* nombre_servidor) ;
int esperar_cliente(int socket_servidor, t_log* log);
void iniciar_servidor_en_hilo(char* puerto, t_log* log, char* nombre_servidor, cliente_handler_fn handler, bool join);
void* aceptar_conexiones_multihilo(void* argumentos);

args_servidor_t* crear_args_servidor(t_log* log,int fd_escucha,cliente_handler_fn handler);




#endif
