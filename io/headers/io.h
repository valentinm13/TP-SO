#ifndef IO_H
#define IO_H

#include "io_gestor.h"
#include "io_inicializacion.h"
#include "io_conexion.h"

t_log* io_log;
t_config* io_config;

char* IP_KERNEL;
char* PUERTO_KERNEL;
t_log_level LOG_LEVEL;

char* identificador;

#endif