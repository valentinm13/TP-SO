#ifndef KERNEL_GESTOR_H
#define KERNEL_GESTOR_H

#include <semaphore.h>
#include <utils/headers/configuracion.h>
#include <utils/headers/servidor.h>
#include <utils/headers/cliente.h>
#include <utils/headers/handshake.h>
#include <commons/string.h>
#include <commons/temporal.h>
#include <commons/collections/list.h>
#include <commons/collections/queue.h>
#include <utils/headers/kernel-cpu.h>
#include <utils/headers/kernel-io.h>
#include <utils/headers/kernel-memoria.h>

/****************** VARIABLES GLOBALES *******************/
extern t_log* kernel_log;
extern t_config* kernel_config;
extern t_config* kernel_config_base;
extern char* path_config;

extern int fd_escucha_cpu_dispatch;
extern int fd_escucha_cpu_interrupt;

extern char* IP_MEMORIA;
extern char* PUERTO_MEMORIA;
extern char* PUERTO_ESCUCHA_DISPATCH;
extern char* PUERTO_ESCUCHA_INTERRUPT;
extern char* PUERTO_ESCUCHA_IO;
extern char* ALGORITMO_CORTO_PLAZO;
extern char* ALGORITMO_INGRESO_A_READY;
extern double ALFA;
extern uint64_t ESTIMACION_INICIAL;
extern uint64_t TIEMPO_SUSPENSION;
extern t_log_level LOG_LEVEL;

extern t_dictionary* IOs;
extern t_dictionary* CPUs;

/******************** SEMAFOROS ****************************/
extern pthread_mutex_t mutex_cola_new;
extern pthread_mutex_t mutex_cola_ready;
extern pthread_mutex_t mutex_cola_blocked_io;
extern pthread_mutex_t mutex_cola_susp_ready;
extern pthread_mutex_t mutex_cpus;
extern pthread_mutex_t mutex_ios;
extern pthread_mutex_t mutex_PID_GLOBAL;
extern pthread_mutex_t mutex_procesos_srt;
extern sem_t sem_procesos_ready;
extern sem_t sem_cpus_libres;
extern sem_t sem_planificador_srt;

/****************** COLAS DE ESTADO ***********************/
extern t_list* cola_new;
extern t_list* cola_ready;
extern t_list* cola_blocked_io;
extern t_list* cola_susp_ready;

extern t_queue* procesos_srt;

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

typedef struct {
    uint32_t cantidad_transiciones;
    uint64_t tiempo_acumulado_ms;
} t_estado_metricas;
typedef struct{
    uint32_t pid;
    uint32_t pc;
    char* file_name;
    uint32_t tamanio;
    t_dictionary* metricas;
    estado_pcb estado_actual;
    t_temporal* cronometro_actual;
    double rafaga_estimada;
    pthread_mutex_t mutex_estado;
     // Campos para gestión del timer de suspensión
    timer_t timer_suspension_id;
    bool timer_suspension_activo;
}t_pcb;

 //struct timespec marca_tiempo_estado;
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
    t_pcb* proceso_pendiente;
    t_pcb* proceso_actual;
    pthread_mutex_t mutex_cpu_individual;
    sem_t sem_cpu; 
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