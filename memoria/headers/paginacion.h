#if !defined(PAGINACION_H)
#define PAGINACION_H

#include "memoria_gestor.h"
#include "memoria_funciones.h"

t_tabla_paginas** construir_tablas_nivel(int nivel_actual,int* cantidad_tablas_out, int paginas_a_mapear,int* marcos,int* pagina_actual);
void asignar_tablas_para_proceso(t_proceso* proceso, int* marcos);
void loggear_tablas(t_tabla_paginas* tabla, int nivel_actual, int indent);

// Destruir tablas y liberar marcos 
void liberar_tablas_recursivo(t_tabla_paginas* tabla, int nivel_actual);
void liberar_marcos_desde_tablas(t_tabla_paginas* tabla, int nivel_actual);
void liberar_memoria_proceso(t_proceso* proceso);

int* obtener_marcos_de_proceso(t_proceso* proceso);
void buscar_todos_los_marcos(t_tabla_paginas* tabla, int nivel_actual, int* marcos,int* pagina_actual);

void actualizar_tabla_completa(t_tabla_paginas* tabla_raiz, int* marcos, int paginas_totales);
t_entrada_pagina* obtener_entrada_final(t_tabla_paginas* raiz, int pagina_logica);

void ejecutar_obtencion_de_marco(uint32_t pid,uint32_t* entradas_por_nivel,int fd);
int obtener_marco_desde_entradas(t_tabla_paginas* tabla_raiz, uint32_t* entradas_por_nivel);


#endif // PAGINACION_H
