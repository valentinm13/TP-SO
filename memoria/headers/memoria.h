#ifndef MEMORIA_H
#define MEMORIA_H

#include "memoria_gestor.h"
#include "memoria_inicializacion.h"
#include "memoria_conexiones.h"

t_log* memoria_log;
t_config* memoria_config;

char* PUERTO_ESCUCHA;
int TAM_MEMORIA;
int TAM_PAGINA;
int ENTRADAS_POR_TABLA;
int CANTIDAD_NIVELES;
int RETARDO_MEMORIA;
char* PATH_SWAPFILE;
int RETARDO_SWAP;
t_log_level LOG_LEVEL;
char* DUMP_PATH;


////////////////////////////////////////

int memoria_disponible();

typedef struct {
    int pid;
    int tamanio;
    t_list* instrucciones;
    char* archivo;
} t_proceso;

#endif