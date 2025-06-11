#if !defined(PARSER_ARCHIVO)
#define PARSER_ARCHIVO

#include "memoria_gestor.h"

char* crear_path_completo_archivo(char* nombre_archivo);
t_list* parsear_instrucciones(char* nombre_archivo);
t_instruccion* parsear_linea(char* linea);
void destruir_instruccion(t_instruccion* instruccion);
void mostrar_instrucciones(t_list* instrucciones);
void destruir_lista_instrucciones(t_list* instrucciones);

#endif // PARSER_ARCHIVO
