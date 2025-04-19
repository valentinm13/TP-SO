#ifndef IO_GESTOR_H
#define IO_GESTOR_H


#include <utils/headers/configuracion.h>
#include <utils/headers/cliente.h>
#include <utils/headers/estructuras.h>

extern t_log* io_log;
extern t_config* io_config;

extern char* IP_KERNEL;
extern char* PUERTO_KERNEL;
extern t_log_level LOG_LEVEL;

extern char* identificador;

#endif