#ifndef CONEXION_MEMORIA_H
#define CONEXION_MEMORIA_H

#include "kernel_gestor.h"

int conectar_a_memoria();

bool enviar_proceso_a_memoria(t_pcb* p);
bool solicitar_eliminar_memoria(t_pcb* proceso);
bool enviar_memory_dump(t_pcb* proceso);

#endif 

