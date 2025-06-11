#ifndef MEMORIA_GESTOR_H
#define MEMORIA_GESTOR_H

#include <commons/collections/list.h>
#include <commons/string.h>
#include <commons/bitarray.h>
#include <utils/headers/configuracion.h>
#include <utils/headers/servidor.h>
#include <utils/headers/handshake.h>

extern t_config* memoria_config;
extern t_log* memoria_log;

extern char* PUERTO_ESCUCHA;
extern uint32_t TAM_MEMORIA;
extern uint32_t TAM_PAGINA;
extern uint32_t ENTRADAS_POR_TABLA;
extern uint32_t CANTIDAD_NIVELES;
extern uint32_t RETARDO_MEMORIA;
extern char* PATH_SWAPFILE;
extern uint32_t RETARDO_SWAP;
extern t_log_level LOG_LEVEL;
extern char* DUMP_PATH;
extern char* PATH_INSTRUCCIONES;

extern int MAX_MEMORIA_MOCK;
extern t_list* MEMORIA_MOCK;
//Memoria de usuario
extern t_bitarray* bitarray_marcos;
extern char* bitmap_raw; 
extern int cantidad_marcos;
extern void* memoria_usuario;
extern uint32_t marcos_disponibles;

extern t_list* procesos_en_memoria;


typedef struct {
    int cantidad_paginas;
    int* marcos_asignados;
} t_tabla_marcos;
typedef struct {
    uint32_t pid;
    uint32_t tamanio;
    char* archivo;
    t_list* instrucciones_mock;
    t_list* instrucciones;
    t_tabla_marcos* tabla_marcos;
} t_proceso;


typedef struct {
    int codigo;  
    t_list* parametros; 
} t_instruccion_mock;
typedef struct {
    char* codigo;  
    char** parametros; 
} t_instruccion;

#endif