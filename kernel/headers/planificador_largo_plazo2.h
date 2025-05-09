#ifndef PLANIFICADOR2_H
#define PLANIFICADOR2_H

#include "kernel_conexiones.h"

// Funciones principales
void probar_planificar_lp(void);
void probar_susp_ready(char* archivo,uint32_t tamanio);

t_pcb* syscall_INIT_PROC(char* archivo, uint32_t tamanio);
void syscall_EXIT(t_pcb* proceso);

// Funciones para manipular procesos
void agregar_proceso_a_new(t_pcb* proceso);
void agregar_proceso_a_ready(t_pcb* proceso);
void agregar_proceso_a_susp_ready(t_pcb* proceso);

t_pcb* crear_proceso(char* archivo, uint32_t tamanio);

// Funciones de planificación
void intentar_iniciar_procesos(void);
bool intentar_transicionar_a_ready(t_pcb* proceso, t_list* lista);

// Funciones de planificación específicas
void algoritmo_PMCP(t_pcb* proceso, t_list* lista);
void ordenar_cola_PMCP(t_list* lista);
bool es_el_proceso_mas_chico(t_pcb* pcb, t_list* lista);
bool comparar_por_tamanio(void* a, void* b);

// Funciones de memoria
bool solicitar_memoria_para_proceso(t_pcb* proceso);
void solicitar_liberacion_memoria(t_pcb* proceso);

// Funciones auxiliares
void cambiar_de_estado(t_pcb* proceso, estado_pcb estado);
void actualizar_metricas_estado(t_pcb* pcb, estado_pcb nuevo_estado);
const char* estado_to_string(estado_pcb estado);

#endif