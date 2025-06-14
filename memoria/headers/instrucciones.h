#if !defined(INSTRUCCIONES_H)
#define INSTRUCCIONES_H

#include "memoria_gestor.h"
#include "memoria_funciones.h"

char* crear_path_completo_archivo(char* nombre_archivo);
t_list* parsear_instrucciones(char* nombre_archivo);
t_instruccion* parsear_linea(char* linea);
void mostrar_instrucciones(t_list* instrucciones);
void destruir_instruccion(void* instr_ptr);
void liberar_instrucciones(t_proceso* proceso);

t_instruccion* obtener_instruccion(uint32_t pid, uint32_t pc);
void ejecutar_solicitud_instruccion(uint32_t pid, uint32_t pc, int fd);

#endif // INSTRUCCIONES_H
