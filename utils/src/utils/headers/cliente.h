#ifndef UTILS_CONEXIONES_CLIENTE_H_
#define UTILS_CONEXIONES_CLIENTE_H_

#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<unistd.h>
#include<netdb.h>
#include<string.h>
#include<commons/log.h>
#include <errno.h> 
#include <pthread.h>

int crear_conexion(char *ip, char* puerto,t_log* log);
#endif