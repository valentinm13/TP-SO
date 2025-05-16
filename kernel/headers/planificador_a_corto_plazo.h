#ifndef PLANIFICADOR_CORTO_H
#define PLANIFICADOR_CORTO_H

#include "kernel_funciones.h"

void iniciar_planificador_corto_plazo();
void* planificador_corto_plazo(void* _);
t_pcb* elegir_proceso_ready();
bool comparar_por_rafaga(void* a, void* b);
void enviar_proceso_a_cpu(t_cpu* cpu, t_pcb* proceso);
t_cpu* obtener_cpu_libre();

void* planificador_corto_plazo_proxima_version(void* _);

#endif