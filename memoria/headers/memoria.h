#ifndef MEMORIA_H
#define MEMORIA_H

#include "memoria_gestor.h"
#include "memoria_inicializacion.h"
#include "memoria_conexiones.h"
#include "memoria_mock.h"
#include "parser_archivo.h"

t_log* memoria_log;
t_config* memoria_config;

char* PUERTO_ESCUCHA;
uint32_t TAM_MEMORIA;
uint32_t TAM_PAGINA;
uint32_t ENTRADAS_POR_TABLA;
uint32_t CANTIDAD_NIVELES;
uint32_t RETARDO_MEMORIA;
char* PATH_SWAPFILE;
uint32_t RETARDO_SWAP;
t_log_level LOG_LEVEL;
char* DUMP_PATH;
char* PATH_INSTRUCCIONES;

int MAX_MEMORIA_MOCK;
t_list* MEMORIA_MOCK;

#endif