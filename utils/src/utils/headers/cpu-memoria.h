#ifndef CPU_MEMORIA_H
#define CPU_MEMORIA_H

#include "serializacion.h"
#include "commons/collections/list.h"
#include "commons/string.h"

/******************* SOLICITUD INSTRUCCION ********************/
typedef struct {
    uint32_t pid;
    uint32_t pc;
}solicitud_instruccion;

void enviar_solicitud_instruccion(uint32_t pid,uint32_t pc, int fd_cliente);
solicitud_instruccion* recibir_solicitud_instruccion(int fd_cliente);

void enviar_instruccion(char* codigo, char** parametros, int fd_cliente);
t_buffer* recibir_instruccion(int fd_cliente);

/***************** SOLICITUD DE MARCO********************/

typedef struct {
    uint32_t pid;
    uint32_t cantidad_entradas;
    uint32_t* entrada_nivel;
}solicitud_de_marco;

t_paquete* crear_solicitud_de_marco(uint32_t pid, uint32_t* entradas_nivel, uint32_t cantidad_entradas);
void enviar_solicitud_de_marco(uint32_t pid, uint32_t* entradas_nivel, uint32_t cantidad_entradas, int fd_cliente);
solicitud_de_marco* recibir_solicitud_de_marco(int fd_cliente);

/***************** MARCO********************/

void enviar_marco(int marco, int fd);
int recibir_marco(int fd);

/********************** SOLICITUD DE READ *********************/

typedef struct{
    uint32_t pid;
    uint32_t direccion_fisica;
    uint32_t tamanio;
}solicitud_read;

 t_paquete* crear_solicitud_read(uint32_t pid,uint32_t direccion_fisica, uint32_t tamanio);
 void enviar_solicitud_read(uint32_t pid,uint32_t direccion_fisica, uint32_t tamanio,int fd);
 solicitud_read* recibir_solicitud_read(int fd);

/*********************** READ ***********************/

void enviar_contenido_read(char* contenido,int fd);
char* recibir_contenido_read(int fd);

/********************** SOLICITUD DE WRITE *********************/

typedef struct{
    uint32_t pid;
    uint32_t direccion_fisica;
    char* contenido;
}solicitud_write;

t_paquete* crear_solicitud_write(uint32_t pid,uint32_t direccion_fisica,char* contenido);
void enviar_solicitud_write(uint32_t pid,uint32_t direccion_fisica,char* contenido,int fd);
solicitud_write* recibir_solicitud_write(int fd);
void liberar_solicitud_write(solicitud_write* solicitud);


 /********************** SOLICITUD CONTENIDO PAGINA*********************/
 typedef struct{
    uint32_t pid;
    uint32_t direccion_fisica;
}solicitud_contenido_pagina;

t_paquete* crear_solicitud_contenido_pagina(uint32_t pid,uint32_t direccion_fisica);
void enviar_solicitud_contenido_pagina(uint32_t pid,uint32_t direccion_fisica,int fd);
solicitud_contenido_pagina * recibir_solicitud_contenido_pagina(int fd);

 /**********************  CONTENIDO PAGINA *********************/

void enviar_contenido_pagina(uint32_t tamanio,void* contenido,int fd);
void* recibir_contenido_pagina(int fd);

 /********************** ACTUALIZACION PAGINA *********************/

  typedef struct {
    uint32_t pid;
    uint32_t direccion_fisica;
    void* contenido;
 }actualizacion_pagina;

t_paquete* crear_actualizacion_pagina(uint32_t pid,uint32_t direccion_fisica,uint32_t tamanio,void* contenido);
void enviar_actualizacion_pagina(uint32_t pid,uint32_t direccion_fisica ,uint32_t tamanio,void* contenido,int fd);
actualizacion_pagina* recibir_actualizacion_pagina(int fd);
void liberar_actualizacion_pagina(actualizacion_pagina* actualizacion_pagina);

#endif