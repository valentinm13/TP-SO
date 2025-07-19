#ifndef MEMORIA_GESTOR_H
#define MEMORIA_GESTOR_H

#include <commons/collections/list.h>
#include <commons/string.h>
#include <commons/bitarray.h>
#include <math.h>
#include <utils/headers/configuracion.h>
#include <utils/headers/servidor.h>
#include <utils/headers/handshake.h>
#include "utils/headers/cpu-memoria.h"
#include "utils/headers/kernel-memoria.h"
#include <sys/stat.h>
#include <sys/types.h>

extern t_config* memoria_config_base;
extern t_config* memoria_config;
extern char* path_config;
extern t_log* memoria_log;

extern char* PUERTO_ESCUCHA;
extern uint32_t TAM_MEMORIA;
extern uint32_t TAM_PAGINA;
extern uint32_t ENTRADAS_POR_TABLA;
extern uint32_t CANTIDAD_NIVELES;
extern uint32_t RETARDO_MEMORIA;
extern char* PATH_SWAPFILE;
extern uint32_t RETARDO_SWAP;
extern char* SWAP_ADMINISTRADO; 
extern t_log_level LOG_LEVEL;
extern char* DUMP_PATH;
extern char* PATH_INSTRUCCIONES;

//swap
extern uint32_t offset_swap_actual;
extern t_bitarray* bitmap_swap;


//Memoria de usuario
extern t_bitarray* bitarray_marcos;
extern char* bitmap_raw; 
extern int cantidad_marcos;
extern void* memoria_usuario;
extern uint32_t marcos_disponibles;
extern uint32_t memoria_max_por_proceso;

extern t_list* procesos_en_memoria;

// Semaforos 
extern pthread_mutex_t mutex_memoria_disponible;
extern pthread_mutex_t mutex_memoria_usuario;
extern pthread_mutex_t mutex_procesos_en_memoria;
extern pthread_mutex_t mutex_swap;


typedef struct t_tabla_paginas t_tabla_paginas;
typedef struct t_entrada_pagina t_entrada_pagina;

struct t_entrada_pagina {
    t_tabla_paginas* siguiente_nivel;       // NULL si es nivel hoja
    int marco_fisico;                       // -1 si no aplica
};

struct t_tabla_paginas {
    t_entrada_pagina** entradas;
};

typedef struct {
    uint32_t pagina;
    uint32_t offset_en_swap;
}t_pagina_en_swap;

typedef struct {
    uint32_t accesos_tablas;
    uint32_t instrucciones_solicitadas;
    uint32_t bajadas_a_swap;
    uint32_t subidas_a_memoria;
    uint32_t lecturas;
    uint32_t escrituras;
} t_metricas_proceso;


typedef struct {
    uint32_t pid;
    uint32_t tamanio;
    t_list* instrucciones;
    t_tabla_paginas* tabla_raiz;
    t_list* paginas_en_swap;
    t_metricas_proceso* metricas;
} t_proceso;
typedef struct {
    char* codigo;  
    char** parametros; 
} t_instruccion;


#endif