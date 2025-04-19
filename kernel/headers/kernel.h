#ifndef KERNEL_H
#define KERNEL_H

#include "kernel_gestor.h"
#include "kernel_inicializacion.h"
#include "kernel_conexiones.h"


t_log* kernel_log;
t_config* kernel_config;

char* IP_MEMORIA;
char* PUERTO_MEMORIA;
char* PUERTO_ESCUCHA_DISPATCH;
char* PUERTO_ESCUCHA_INTERRUPT;
char* PUERTO_ESCUCHA_IO;
char* ALGORITMO_PLANIFICACION;
char* ALGORITMO_COLA_NEW;
double ALFA;
double TIEMPO_SUSPENSION;
t_log_level LOG_LEVEL;

/************ fd-io ************/
t_list* lista_io;


#endif