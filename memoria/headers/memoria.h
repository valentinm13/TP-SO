#ifndef MEMORIA_H
#define MEMORIA_H

#include "memoria_gestor.h"
#include "memoria_inicializacion.h"
#include "inicializar_estructuras_memoria.h"
#include "memoria_conexiones.h"
#include "memoria_usuario.h"
#include "memoria_mock.h"
#include "memoria_funciones.h"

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

// Memoria de usuario
void* memoria_usuario;
t_bitarray* bitarray_marcos;
char* bitmap_raw; 
int cantidad_marcos;
uint32_t marcos_disponibles;


t_list* procesos_en_memoria;

#endif