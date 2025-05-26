#ifndef KERNEL_H
#define KERNEL_H

#include "kernel_gestor.h"
#include "kernel_inicializacion.h"
#include "kernel_conexiones.h"
#include "syscalls.h"
#include "planificador_a_corto_plazo.h"
#include "inicializacion_estructuras_planificacion.h"

t_log* kernel_log;
t_config* kernel_config;

uint32_t PID_GLOBAL;

/************** PARAMETROS DE CONFIG *****************/
char* IP_MEMORIA;
char* PUERTO_MEMORIA;
char* PUERTO_ESCUCHA_DISPATCH;
char* PUERTO_ESCUCHA_INTERRUPT;
char* PUERTO_ESCUCHA_IO;
char* ALGORITMO_PLANIFICACION;
char* ALGORITMO_COLA_NEW;
uint32_t ESTIMACION_INICIAL;
double ALFA;
double TIEMPO_SUSPENSION;
t_log_level LOG_LEVEL;

/***************** ALMACENAMIENTO *******************/
t_list* lista_PCBs;
t_dictionary* IOs;
t_dictionary* CPUs;

/****************** COLAS DE ESTADO ***********************/
t_list* cola_new;
t_list* cola_ready;
t_list* cola_blocked_io;
t_list* cola_susp_blocked;
t_list* cola_susp_ready;

/****************** SEMAFOROS ***********************/
pthread_mutex_t mutex_cola_new = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_cola_ready = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_cola_blocked_io = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_cola_susp_blocked = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_cola_susp_ready = PTHREAD_MUTEX_INITIALIZER;
//pthread_mutex_t mutex_inicio_proceso = PTHREAD_MUTEX_INITIALIZER;
// pthread_cond_t cond_inicio_proceso = PTHREAD_COND_INITIALIZER;
pthread_mutex_t mutex_conexion_kernel_memoria = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_cpus = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_ios = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_pcbs = PTHREAD_MUTEX_INITIALIZER;
sem_t sem_planificador_listo;
sem_t sem_procesos_pendientes;
sem_t sem_procesos_ready;
sem_t sem_cpus_libres;

#endif