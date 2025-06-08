#if !defined(MEMORIA_USUARIO_H)
#define MEMORIA_USUARIO_H

#include "memoria_gestor.h"
#include "memoria_funciones.h"

int buscar_marco_libre();
void ocupar_marco(int marco);
void liberar_marco(int marco);
bool esta_ocupado(int marco);
void liberar_memoria();
bool reservar_memoria_proceso(uint32_t pid, uint32_t tamanio,char* nombre_archivo);
void liberar_memoria_proceso(uint32_t pid);

#endif // MEMORIA_USUARIO_H
