#ifndef PLANIFICADOR_CORTO_H
#define PLANIFICADOR_CORTO_H

#include "kernel_funciones.h"

void iniciar_planificador_corto_plazo();
void* planificador_corto_plazo(void* _);
t_pcb* elegir_proceso_ready();
void enviar_proceso_a_cpu(t_cpu* cpu, t_pcb* proceso);
t_cpu* obtener_cpu_libre();
t_cpu* buscar_cpu_victima(t_pcb* proceso);

// Planificador SRT 
void iniciar_planificador_SRT();
void* algoritmo_SRT(void *_);

void detener_cronometro_de_proceso_en_exec(t_pcb* proceso);
void reanudar_cronometro_de_proceso_en_exec(t_pcb* proceso);

#endif