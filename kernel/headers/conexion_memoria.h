#ifndef CONEXION_MEMORIA_H
#define CONEXION_MEMORIA_H

#include "kernel_gestor.h"

int conectar_a_memoria();

typedef bool (*memoria_callback_fn)(int fd_memoria, t_pcb* proceso);
typedef void (*memoria_resultado_fn)(t_pcb* proceso, bool exito);

bool ejecutar_con_conexion_memoria(t_pcb* proceso, memoria_callback_fn callback, const char* operacion_log, memoria_resultado_fn resultado_handler);

bool callback_enviar_proceso(int fd, t_pcb* proceso);
bool callback_finalizar_proceso(int fd, t_pcb* proceso);
bool callback_suspender_proceso(int fd, t_pcb* proceso);
bool callback_des_suspender_proceso(int fd, t_pcb* proceso);

bool solicitar_memoria_para_proceso(t_pcb* proceso); 
bool solicitar_eliminar_memoria(t_pcb* proceso);
bool solicitar_suspension_de_proceso(t_pcb* proceso);
bool solicitar_des_suspension_de_proceso(t_pcb* proceso);

#endif 

