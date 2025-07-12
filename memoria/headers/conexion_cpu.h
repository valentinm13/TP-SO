#if !defined(CONEXION_CPU_H)
#define CONEXION_CPU_H

#include "memoria_gestor.h"
#include "memoria_usuario.h"


void atender_CPU(int fd);

void ejecutar_solicitud_instruccion(uint32_t pid, uint32_t pc, int fd);
void ejecutar_obtencion_de_marco(uint32_t pid,uint32_t* entradas_por_nivel,int fd);
void ejecutar_solicitud_read(uint32_t pid,uint32_t direccion_fisica,uint32_t tamanio,int fd);
void ejecutar_solicitud_write(uint32_t pid,uint32_t direccion_fisica,char* contenido,int fd);
void ejecutar_solicitud_contenido_pagina(uint32_t pid,uint32_t direccion_fisica,int fd);
void ejecutar_actualizacion_pagina(uint32_t pid,uint32_t direccion_fisica,void* contenido, int fd);


#endif // CONEXION_CPU_H
