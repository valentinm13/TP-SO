#ifndef MEMORIA_H
#define MEMORIA_H

#include "memoria_gestor.h"
#include "memoria_inicializacion.h"
#include "inicializar_estructuras_memoria.h"
#include "memoria_conexiones.h"
#include "memoria_usuario.h"

t_log* memoria_log;
t_config* memoria_config_base;
t_config* memoria_config;
char* path_config;

char* PUERTO_ESCUCHA;
uint32_t TAM_MEMORIA;
uint32_t TAM_PAGINA;
uint32_t ENTRADAS_POR_TABLA;
uint32_t CANTIDAD_NIVELES;
uint32_t RETARDO_MEMORIA;
char* PATH_SWAPFILE;
uint32_t RETARDO_SWAP;
char* SWAP_ADMINISTRADO;
t_log_level LOG_LEVEL;
char* DUMP_PATH;
char* PATH_INSTRUCCIONES;

//swap
uint32_t offset_swap_actual = 0;
t_bitarray* bitmap_swap; 

// Memoria de usuario
void* memoria_usuario; 
t_bitarray* bitarray_marcos;
char* bitmap_raw; 
int cantidad_marcos; 
uint32_t marcos_disponibles; 
uint32_t memoria_max_por_proceso;

t_list* procesos_en_memoria; 

// Semaforos 

pthread_mutex_t mutex_memoria_disponible = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_memoria_usuario = PTHREAD_MUTEX_INITIALIZER; 
pthread_mutex_t mutex_procesos_en_memoria = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_swap = PTHREAD_MUTEX_INITIALIZER;


#endif