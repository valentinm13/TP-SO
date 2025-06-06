#ifndef KERNEL_MEMORIA_H
#define KERNEL_MEMORIA_H

#include "serializacion.h"

/***************** SOLICITUD NUEVO PROCESO ******************/
typedef struct {
    uint32_t pid;
    uint32_t tamanio;
    char* file_name;
}solicitud_nuevo_proceso;


t_paquete* crear_solicitud_nuevo_proceso(uint32_t pid, uint32_t tamanio, char* file_name);
void enviar_solicitud_nuevo_proceso(uint32_t pid, uint32_t tamanio, char* file_name,int fd);
solicitud_nuevo_proceso* recibir_solicitud_nuevo_proceso(int fd);
void liberar_solicitud_nuevo_proceso(solicitud_nuevo_proceso* solicitud_nuevo_proceso);

/***************** SOLICITUD FINALIZACION PROCESO ******************/

void enviar_solicitud_finalizacion_proceso(uint32_t pid,int fd);
uint32_t recibir_solicitud_finalizacion_proceso(int fd);

/*********************** MEMORY DUMP *******************************/

void enviar_solicitud_memory_dump(uint32_t pid,int fd);
uint32_t recibir_solicitud_memory_dump(int fd);

/************* SOLICITUD DE SUSPENSION DE PROCESO ****************/

void enviar_solicitud_suspension_proceso(uint32_t pid,int fd);
uint32_t recibir_solicitud_suspension_proceso(int fd);

/*********************** SOLICITUD DE DES-SUSPENSION DE PROCESO *******************************/

void enviar_solicitud_des_suspension_proceso(uint32_t pid,int fd);
uint32_t recibir_solicitud_des_suspension_proceso(int fd);

#endif