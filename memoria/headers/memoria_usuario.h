#if !defined(MEMORIA_USUARIO_H)
#define MEMORIA_USUARIO_H

#include "memoria_gestor.h"
#include "paginacion.h"
#include "instrucciones.h"

void nuevo_proceso_en_memoria(uint32_t pid, uint32_t tamanio, char* nombre_archivo,int fd);
void crear_proceso_en_memoria(uint32_t pid, uint32_t tamanio, char* nombre_archivo);

void eliminar_proceso_en_memoria(uint32_t pid,int fd);

void* leer_memoria_fisica(uint32_t direccion);
void escribir_memoria_fisica(uint32_t direccion, void* valor, uint32_t tamanio);
void* obtener_pagina_por_marco(int marco);
void actualizar_pagina(uint32_t direccion_fisica,void* contenido);
void memoria_write(uint32_t direccion_fisica, char* texto);
char* memoria_read(uint32_t direccion_fisica, uint32_t tamanio);

void ejecutar_solicitud_read(uint32_t direccion_fisica,uint32_t tamanio,int fd);
void ejecutar_solicitud_write(uint32_t direccion_fisica,char* contenido,int fd);
void ejecutar_solicitud_contenido_pagina(uint32_t direccion_fisica,int fd);
void ejecutar_actualizacion_pagina(uint32_t direccion_fisica,void* contenido, int fd);

void suspender_proceso(t_proceso* proceso);
void des_suspender_proceso(t_proceso* proceso);

#endif // MEMORIA_USUARIO_H
