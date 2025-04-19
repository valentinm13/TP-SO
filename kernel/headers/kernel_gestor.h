#ifndef KERNEL_GESTOR_H
#define KERNEL_GESTOR_H

#include <utils/headers/configuracion.h>
#include <utils/headers/servidor.h>
#include <utils/headers/cliente.h>
#include <utils/headers/estructuras.h>

/****************** VARIABLES GLOBALES *******************/
extern t_log* kernel_log;
extern t_config* kernel_config;

extern char* IP_MEMORIA;
extern char* PUERTO_MEMORIA;
extern char* PUERTO_ESCUCHA_DISPATCH;
extern char* PUERTO_ESCUCHA_INTERRUPT;
extern char* PUERTO_ESCUCHA_IO;
extern char* ALGORITMO_PLANIFICACION;
extern char* ALGORITMO_COLA_NEW;
extern double ALFA;
extern double TIEMPO_SUSPENSION;
extern t_log_level LOG_LEVEL;

extern t_list* lista_io;


#endif