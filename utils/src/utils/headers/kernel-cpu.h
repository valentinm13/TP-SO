#ifndef KERNEL_CPU_H
#define KERNEL_CPU_H

#include "serializacion.h"

/********* SOLICITUD KERNEL - CPU *********/
typedef struct {
    uint32_t pid;
    uint32_t pc;
} solicitud_cpu;

typedef struct {
    uint32_t pid;
    uint32_t pc;
} finalizacion_cpu;

t_paquete* crear_solicitud_cpu(uint32_t pid, uint32_t pc);
void enviar_solicitud_cpu(uint32_t pid,uint32_t pc, int fd_cliente);
solicitud_cpu* recibir_solicitud_cpu(int fd_cliente);
void enviar_finalizacion_cpu(uint32_t pid,uint32_t pc, int fd_cliente);
finalizacion_cpu* recibir_finalizacion_cpu(int fd_cliente);

#endif