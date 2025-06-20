#if !defined(CONEXION_KERNEL_H)
#define CONEXION_KERNEL_H

#include "memoria_gestor.h"
#include "memory_dump.h"
#include "suspension.h"


void atender_kernel(int fd);
void nuevo_proceso_en_memoria(uint32_t pid, uint32_t tamanio, char* nombre_archivo,int fd);
void ejecutar_finalizacion_proceso_en_memoria(uint32_t pid,int fd);
void ejecutar_memory_dump(uint32_t pid,int fd);
void ejecutar_suspension_proceso(uint32_t pid,int fd);
void ejecutar_des_suspension_proceso(uint32_t pid,int fd);


#endif // CONEXION_KERNEL_H
