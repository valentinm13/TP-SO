#ifndef KERNEL_IO_H
#define KERNEL_IO_H

#include "serializacion.h"

/******************************** SOLICITUD IO - FINALIZACION IO ***************************/
typedef struct {
    uint32_t pid;
    uint32_t tiempo;
}solicitud_io;

t_paquete* crear_solicitud_io(uint32_t pid,uint32_t tiempo);
void enviar_solicitud_io(uint32_t pid,uint32_t tiempo, int fd_cliente);
solicitud_io recibir_solicitud_io(int fd_cliente);

t_paquete* crear_finalizacion_io(uint32_t pid);
void enviar_finalizacion_io(uint32_t pid,int fd_cliente);
uint32_t recibir_finalizacion_io(int fd_cliente);

#endif

