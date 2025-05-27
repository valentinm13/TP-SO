#ifndef KERNEL_FUNCIONES_H
#define KERNEL_FUNCIONES_H

#include "kernel_gestor.h"

/******************* PCB *****************************/
t_pcb* crear_proceso(char* archivo, uint32_t tamanio);
void agregar_proceso(t_pcb* proceso);
void actualizar_metricas_estado(t_pcb* pcb, estado_pcb nuevo_estado);
void cambiar_de_estado(t_pcb* proceso,estado_pcb estado);
const char* estado_to_string(estado_pcb estado);
t_pcb* buscar_proceso_por_PID(uint32_t PID);
bool actualizar_pc_de_proceso(t_pcb* proceso, uint32_t pc);

/**********************BLOQUEADO IO************************/
bloqueado_io* crear_bloqueado_io(t_pcb* proceso,char* nombre_io,uint32_t tiempo);
void remover_proceso_blocked_io(t_pcb* proceso);
void destruir_bloqueado_io(bloqueado_io* bloqueado);
bloqueado_io* encontrar_bloqueado_io(t_pcb* proceso);

/***************** PLANIFICACION *************************/
void ordenar_cola_PMCP(t_list* lista);
bool comparar_por_tamanio(void* a, void* b);
bool es_el_proceso_mas_chico(t_pcb* pcb, t_list* lista);

/******************* CPU *****************************/
t_cpu* crear_cpu(char* id,int fd_dispatch,int fd_interrupt);
t_cpu* registar_cpu(char* id_cpu, int fd, bool es_dispatch);
void liberar_cpu(t_cpu* cpu);

/******************* IO *****************************/
t_io* crear_io(char* nombre,int fd);
t_io* registrar_io(char* nombre,int fd);
t_io* encontrar_io_libre(t_list* lista_ios);
bool io_esta_libre(void* elem);
void remover_io();
void eliminar_io();

/**************** FUNCIONES AUXILIARES **************/
void esperar_enter();
void esperar_char(char _char);

#endif