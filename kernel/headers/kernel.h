#ifndef KERNEL_H
#define KERNEL_H

#include "kernel_gestor.h"
#include "kernel_inicializacion.h"
#include "kernel_conexiones.h"
#include "kernel_estructuras_planificacion.h"
#include "planificador_largo_plazo2.h"


t_log* kernel_log;
t_config* kernel_config;

char* IP_MEMORIA;
char* PUERTO_MEMORIA;
char* PUERTO_ESCUCHA_DISPATCH;
char* PUERTO_ESCUCHA_INTERRUPT;
char* PUERTO_ESCUCHA_IO;
char* ALGORITMO_PLANIFICACION;
char* ALGORITMO_COLA_NEW;
double ALFA;
double TIEMPO_SUSPENSION;
t_log_level LOG_LEVEL;

uint32_t PID_GLOBAL;

t_list* lista_io; // Cambiar en un futuro

/****************** COLAS DE ESTADO ***********************/
t_list* cola_new;
t_list* cola_ready;
t_list* cola_blocked;
t_list* cola_susp_blocked;
t_list* cola_susp_ready;

/****************** SEMAFOROS ***********************/
pthread_mutex_t mutex_cola_new = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_cola_ready = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_cola_blocked = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_cola_susp_blocked = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_cola_susp_ready = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_inicio_proceso = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_conexion_kernel_memoria = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond_inicio_proceso = PTHREAD_COND_INITIALIZER;
sem_t sem_planificador_listo;
sem_t sem_procesos_pendientes;










#endif