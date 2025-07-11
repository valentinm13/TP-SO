#ifndef KERNEL_FUNCIONES_H
#define KERNEL_FUNCIONES_H

#include "kernel_gestor.h"
#include <time.h>
#include <signal.h>
#include <string.h>
#include <stdio.h>
#include "conexion_memoria.h"


/******************* PCB *****************************/
t_pcb* crear_pcb(char* file_name, uint32_t tamanio);
void actualizar_metricas_estado(t_pcb* pcb, estado_pcb nuevo_estado);
void cambiar_de_estado(t_pcb* proceso,estado_pcb estado);
const char* estado_to_string(estado_pcb estado);
void eliminar_pcb(t_pcb* pcb);

//Metricas
t_dictionary* inicializar_metricas_estados();
void cambiar_de_estado(t_pcb* proceso,estado_pcb estado);
void actualizar_metricas_estado(t_pcb* pcb, estado_pcb nuevo_estado);
void eliminar_metricas_de_proceso(t_pcb* pcb);
t_estado_metricas* crear_nuevo_estado_metricas();
void eliminar_estado_metricas(t_estado_metricas* estado_metricas);
t_estado_metricas* buscar_metricas_de_estado(t_dictionary* metricas,estado_pcb estado_proceso);
const char* estado_to_string(estado_pcb estado);
bool actualizar_pc_de_proceso(t_pcb* proceso, uint32_t pc);
void log_metricas_proceso(t_pcb* pcb);
//Suspension
typedef struct{
    t_pcb* proceso;
    timer_t timer_id;
}t_timer_suspension;
void iniciar_timer_suspension(t_pcb* proceso, uint64_t tiempo_suspension_ms);
void handler_timer_suspension(union sigval val);
/**********************BLOQUEADO IO************************/
bloqueado_io* crear_bloqueado_io(t_pcb* proceso,char* nombre_io,uint32_t tiempo);
void remover_proceso_blocked_io(t_pcb* proceso);
void destruir_bloqueado_io(bloqueado_io* bloqueado);
bloqueado_io* encontrar_bloqueado_io(t_pcb* proceso);

/***************** PLANIFICACION *************************/
void ordenar_cola_PMCP(t_list* lista);
bool comparar_por_tamanio(void* a, void* b);
bool es_el_proceso_mas_chico(t_pcb* pcb, t_list* lista);

void ordenar_cola_por_rafaga(t_list* lista);
bool comparar_por_rafaga(void* a, void* b);

double estimar_siguiente_rafaga(double rafaga_anterior ,double alfa, double rafaga_real_ms);

/******************* CPU *****************************/
t_cpu* crear_cpu(char* id,int fd_dispatch,int fd_interrupt);
t_cpu* registar_cpu(char* id_cpu, int fd, bool es_dispatch);
void liberar_cpu(t_cpu* cpu, bool por_desalojo);
void ocupar_cpu(t_cpu* cpu, t_pcb* proceso);

/******************* IO *****************************/
typedef struct {
    t_pcb* proceso;
    char* nombre_io;
    uint32_t tiempo;
} t_syscall_io_args;

t_syscall_io_args* crear_t_syscall_io_args(t_pcb* proceso,char* nombre_io, uint32_t tiempo);
void eliminar_t_syscall_io_args(t_syscall_io_args* args);
t_io* crear_io(char* nombre,int fd);
t_io* registrar_io(char* nombre,int fd);
t_io* encontrar_io_libre(t_list* lista_ios);
bool io_esta_libre(void* elem);
void remover_io();
void eliminar_io();

/**************** FUNCIONES AUXILIARES **************/
void esperar_enter();

#endif