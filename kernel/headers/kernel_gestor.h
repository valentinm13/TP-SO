#ifndef KERNEL_GESTOR_H
#define KERNEL_GESTOR_H

#include <utils/headers/configuracion.h>
#include <utils/headers/servidor.h>
#include <utils/headers/cliente.h>
#include <utils/headers/handshake.h>
#include <utils/headers/kernel-io.h>
#include <commons/string.h>
#include <commons/temporal.h>
#include <commons/collections/list.h>
#include <semaphore.h>
#include <utils/headers/kernel-cpu.h>

/****************** VARIABLES GLOBALES *******************/
extern t_log* kernel_log;
extern t_config* kernel_config;

extern char* IP_MEMORIA;
extern char* PUERTO_MEMORIA;
extern char* PUERTO_ESCUCHA_DISPATCH;
extern char* PUERTO_ESCUCHA_INTERRUPT;
extern char* PUERTO_ESCUCHA_IO;
extern char* ALGORITMO_PLANIFICACION;
extern char* ALGORITMO_COLA_NEW;
extern double ALFA;
extern uint32_t ESTIMACION_INICIAL;
extern double TIEMPO_SUSPENSION;
extern t_log_level LOG_LEVEL;

extern t_list* lista_PCBs;
extern t_dictionary* IOs;
extern t_dictionary* CPUs;

/******************** SEMAFOROS ****************************/
extern pthread_mutex_t mutex_cola_new;
extern pthread_mutex_t mutex_cola_ready;
extern pthread_mutex_t mutex_cola_blocked_io;
extern pthread_mutex_t mutex_cola_susp_blocked;
extern pthread_mutex_t mutex_cola_susp_ready;
//extern pthread_mutex_t mutex_inicio_proceso;
//extern pthread_cond_t cond_inicio_proceso;
extern pthread_mutex_t mutex_cpus;
extern pthread_mutex_t mutex_ios;
extern pthread_mutex_t mutex_pcbs;
extern pthread_mutex_t mutex_conexion_kernel_memoria;
extern sem_t sem_planificador_listo;
extern sem_t sem_procesos_pendientes;
extern sem_t sem_procesos_ready;
extern sem_t sem_cpus_libres;

/****************** COLAS DE ESTADO ***********************/
extern t_list* cola_new;
extern t_list* cola_ready;
extern t_list* cola_blocked_io;
extern t_list* cola_susp_blocked;
extern t_list* cola_susp_ready;

/****************** PCB ***********************/
extern uint32_t PID_GLOBAL;
typedef enum{
    NEW,
    READY,
    SUSP_READY,
    BLOCKED,
    SUSP_BLOCKED,
    EXEC,
    EXIT
}estado_pcb;
typedef struct{
    uint32_t pid;
    uint32_t pc;
    char* path_archivo;
    uint32_t tamanio;
    t_dictionary* metricas;
    estado_pcb estado_actual;
    t_temporal* temporizador_estado_actual;
    uint32_t rafaga_estimada;
}t_pcb;

typedef struct {
    uint32_t cantidad_transiciones;
    uint64_t tiempo_acumulado_ms;
} t_estado_metricas;

typedef enum{
    OCUPADO,
    LIBRE
}estado;

/************** CPU *******************/

typedef struct{
    char *id;
    int fd_dispatch;
    int fd_interrupt;
    estado estado;
    t_pcb* proceso_actual;
}t_cpu;

/************** IO *******************/

typedef struct{
    char *nombre;
    int fd;
    estado estado;
    t_pcb* proceso_actual;
}t_io;

/************ PROCESOS BLOQUEADOS POR IO ***********/
typedef struct{
    t_pcb* proceso;
    char* nombre_io;
    estado estado;
    uint32_t tiempo;
}bloqueado_io;

#endif