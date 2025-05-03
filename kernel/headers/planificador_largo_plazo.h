#ifndef PLANIFICADOR_A_LARGO_PLAZO_H
#define PLANIFICADOR_A_LARGO_PLAZO_H

#include "kernel_funciones.h"

void probar_planificar_lp();

void proceso_a_susp_ready(char* archivo,uint32_t tamanio);
void agregar_a_susp_ready(t_pcb* proceso);

void syscall_init_proc(char* archivo,uint32_t tamanio);
void iniciar_planificador_a_largo_plazo();
void intentar_iniciar_procesos();
void iniciar_proceso(char* archivo,uint32_t tamanio);
void agregar_a_new(t_pcb* proceso);
void agregar_a_ready(t_pcb* proceso);
void cambiar_de_estado(t_pcb* proceso,estado_pcb estado);
const char* estado_to_string(estado_pcb estado);
void actualizar_metricas_estado(t_pcb* pcb, estado_pcb nuevo_estado);
bool solicitar_memoria_y_cargar(t_pcb* proceso);
t_pcb* crear_proceso(char* archivo, uint32_t tamanio);
void ordenar_cola_new_PMCP();
bool comparar_por_tamanio(void* a, void* b);


#endif