#ifndef KERNEL_FUNCIONES_H
#define KERNEL_FUNCIONES_H

#include "kernel_gestor.h"

/******************* PCB *****************************/
t_pcb* crear_proceso(char* archivo, uint32_t tamanio);
void agregar_proceso(t_pcb* proceso);
void actualizar_metricas_estado(t_pcb* pcb, estado_pcb nuevo_estado);
void cambiar_de_estado(t_pcb* proceso,estado_pcb estado);
const char* estado_to_string(estado_pcb estado);

/************* PLANIFICACION *************************/
void ordenar_cola_PMCP(t_list* lista);
bool comparar_por_tamanio(void* a, void* b);
void algoritmo_PMCP(t_pcb* proceso,t_list* lista);
bool es_el_proceso_mas_chico(t_pcb* pcb, t_list* lista);

/******************* CPU *****************************/
t_cpu* crear_cpu(char* id,int fd_dispatch,int fd_interrupt);
void agregar_cpu(char* id,int fd_dispatch,int fd_interrupt);

/******************* IO *****************************/
t_io* crear_io(char* nombre,int fd);
void agregar_io(t_io* io);
void remover_proceso_blocked_io(t_pcb* proceso);
void destruir_bloqueado_io(void* elem);
t_io* encontrar_io_libre(t_list* lista_ios);
bool io_esta_libre(void* elem);

#endif