#if !defined(MEMORIA_FUNCIONES_H)
#define MEMORIA_FUNCIONES

#include "memoria_gestor.h"
#include "parser_archivo.h"

t_proceso* crear_proceso(uint32_t pid, uint32_t tamanio,char* nombre_archivo,t_tabla_marcos* tabla_marcos);
void agregar_proceso(uint32_t pid, uint32_t tamanio,char* nombre_archivo,t_tabla_marcos* tabla_marcos);
t_proceso* buscar_proceso(uint32_t pid);
void log_marcos_proceso(uint32_t pid);

#endif // MEMORIA_FUNCIONES
