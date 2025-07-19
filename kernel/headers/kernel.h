#ifndef KERNEL_H
#define KERNEL_H

#include "kernel_gestor.h"
#include "kernel_inicializacion.h"
#include "conexion_cpu.h"
#include "conexion_io.h"
#include "planificador_a_corto_plazo.h"
#include "inicializacion_estructuras_planificacion.h"

void iniciar_conexiones();

t_log* kernel_log;
t_config* kernel_config;
t_config* kernel_config_base;
char* path_config;

uint32_t PID_GLOBAL;

int fd_escucha_cpu_dispatch;
int fd_escucha_cpu_interrupt;

/************** PARAMETROS DE CONFIG *****************/
char* IP_MEMORIA;
char* PUERTO_MEMORIA;
char* PUERTO_ESCUCHA_DISPATCH;
char* PUERTO_ESCUCHA_INTERRUPT;
char* PUERTO_ESCUCHA_IO;
char* ALGORITMO_CORTO_PLAZO;
char* ALGORITMO_INGRESO_A_READY;
double ALFA;
uint64_t ESTIMACION_INICIAL;
uint64_t TIEMPO_SUSPENSION;
t_log_level LOG_LEVEL;

/***************** ALMACENAMIENTO *******************/
t_dictionary* IOs;
t_dictionary* CPUs;

/****************** COLAS DE ESTADO ***********************/
t_list* cola_new;
t_list* cola_ready;
t_list* cola_blocked_io;
t_list* cola_susp_ready;

t_queue* procesos_srt;

/****************** SEMAFOROS ***********************/
pthread_mutex_t mutex_cola_new = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_cola_ready = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_cola_blocked_io = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_cola_susp_ready = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_cpus = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_ios = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_PID_GLOBAL = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_procesos_srt;
sem_t sem_procesos_ready;
sem_t sem_cpus_libres;
sem_t sem_planificador_srt;

#endif