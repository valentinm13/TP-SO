#if !defined(MEMORIA_FUNCIONES_H)
#define MEMORIA_FUNCIONES

#include "memoria_gestor.h"

t_proceso* crear_proceso(uint32_t pid, uint32_t tamanio);
void agregar_proceso(t_proceso* proceso);
t_proceso* buscar_proceso(uint32_t pid);

int calcular_cantidad_de_paginas(int tamanio);
int* reservar_marcos_para_proceso(t_proceso* proceso);
bool hay_memoria_suficiente(uint32_t tamanio);
void ocupar_marco(int marco);
void liberar_marco(int marco);
bool esta_ocupado(int marco);

uint32_t traducir_a_direccion_fisica(int marco,uint32_t desplazamiento);
uint32_t calcular_offset_libre();

t_pagina_en_swap* crear_pagina_en_swap(uint32_t pagina, uint32_t offset);
void liberar_paginas_en_swap(t_proceso* proceso);

void loguear_metricas_proceso(t_proceso* proceso);

#endif // MEMORIA_FUNCIONES
