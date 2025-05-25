#ifndef MEMORIA_GESTOR_H
#define MEMORIA_GESTOR_H

#include <commons/collections/list.h>
#include <utils/headers/configuracion.h>
#include <utils/headers/servidor.h>
#include <utils/headers/handshake.h>

extern t_config* memoria_config;
extern t_log* memoria_log;

extern char* PUERTO_ESCUCHA;
extern int TAM_MEMORIA;
extern int TAM_PAGINA;
extern int ENTRADAS_POR_TABLA;
extern int CANTIDAD_NIVELES;
extern int RETARDO_MEMORIA;
extern char* PATH_SWAPFILE;
extern int RETARDO_SWAP;
extern t_log_level LOG_LEVEL;
extern char* DUMP_PATH;

extern int MAX_MEMORIA_MOCK;
extern t_list* MEMORIA_MOCK;

typedef struct {
    int pid;
    int tamanio;
    char* archivo;
    t_list* instrucciones;
} t_proceso;

typedef struct {
    uint32_t codigo;
    t_list* parametros;
} t_instruccion;

#endif