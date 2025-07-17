#ifndef KERNEL_FUNCIONES_H
#define KERNEL_FUNCIONES_H

#include "kernel_gestor.h"
#include <time.h>
#include <signal.h>
#include <string.h>
#include <stdio.h>
#include "conexion_memoria.h"
#include "planificador_a_corto_plazo.h"


/******************* PCB *****************************/
t_pcb* crear_pcb(char* file_name, uint32_t tamanio);
const char* estado_to_string(estado_pcb estado);
void eliminar_pcb(t_pcb* pcb);

//Metricas
t_dictionary* inicializar_metricas_estados();
void cambiar_de_estado(t_pcb* proceso,estado_pcb estado,bool fue_desalojado);
void actualizar_metricas_estado(t_pcb* pcb, estado_pcb nuevo_estado,bool fue_desalojado);
void eliminar_metricas_de_proceso(t_pcb* pcb);
t_estado_metricas* crear_nuevo_estado_metricas();
void eliminar_estado_metricas(t_estado_metricas* estado_metricas);
t_estado_metricas* buscar_metricas_de_estado(t_dictionary* metricas,estado_pcb estado_proceso);
const char* estado_to_string(estado_pcb estado);
bool evaluar_estado_proceso(t_pcb* proceso, estado_pcb estado_actual);
bool actualizar_pc_de_proceso(t_pcb* proceso, uint32_t pc);
void log_metricas_proceso(t_pcb* pcb);
//Suspension
typedef struct{
    t_pcb* proceso;
    timer_t timer_id;
}t_timer_suspension;

void iniciar_timer_suspension(t_pcb* proceso, uint64_t tiempo_suspension_ms);
void handler_timer_suspension(union sigval val);
void detener_cronometro_de_proceso(t_pcb* proceso);
void reanudar_cronometro_de_proceso(t_pcb* proceso);
/**********************BLOQUEADO IO************************/

bloqueado_io* crear_bloqueado_io(t_pcb* proceso,char* nombre_io,uint32_t tiempo);
void remover_blocked_io(bloqueado_io* bloqueado_io);
void remover_proceso_blocked_io(t_pcb* proceso);
void destruir_bloqueado_io(bloqueado_io* bloqueado);
bloqueado_io* encontrar_bloqueado_io(t_pcb* proceso);

/***************** PLANIFICACION *************************/
void ordenar_cola_PMCP(t_list* lista);
bool comparar_por_tamanio(void* a, void* b);
bool es_el_proceso_mas_chico(t_pcb* pcb, t_list* lista);

void ordenar_cola_por_rafaga(t_list* lista);
bool comparar_por_rafaga(void* a, void* b);

double estimar_siguiente_rafaga_post_desalojo(double rafaga_anterior,double rafaga_real_ms);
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
void liberar_io(t_io* io);
void ocupar_io(t_io *io,t_pcb* proceso);
void destruir_io(t_io* io);
void eliminar_io(t_io* io);
bool verificar_si_es_la_ultima_io(t_io* io);

/**************** FUNCIONES PARA MANIPULAR COLAS**************/

void agregar_proceso_a_new(t_pcb* proceso);
void manejar_planificacion_new(t_pcb* proceso);
void aplicar_planificacion_cola_new_o_susp_ready(t_list* lista, t_pcb* proceso);
bool intentar_cargar_en_memoria_y_ready(t_list* lista, t_pcb* proceso);
void agregar_proceso_a_ready(t_pcb* proceso);
void agregar_proceso_a_ready_post_desalojo(t_pcb* proceso);
void aplicar_planificacion_cola_ready(t_pcb* proceso);
void agregar_proceso_a_susp_ready(t_pcb* proceso);
void agregar_proceso_a_blocked_io(t_pcb* proceso,char* nombre_io, uint32_t tiempo);
void cambiar_proceso_a_ready_correspondiente(t_pcb* proceso);

bool hay_proceso_disponible(t_pcb** proceso, t_list** lista_origen);
void intentar_iniciar_procesos();

/**************** FUNCIONES AUXILIARES **************/
void esperar_enter();

#endif