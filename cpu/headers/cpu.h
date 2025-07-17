#ifndef CPU_H
#define CPU_H

#include "cpu_gestor.h"
#include "cpu_inicializacion.h"
#include "cpu_conexiones.h"

t_config* cpu_config_base;
t_config* cpu_config;
char* path_config;

t_log* cpu_log;

char* IP_MEMORIA;
char* PUERTO_MEMORIA;
char* IP_KERNEL;
char* PUERTO_KERNEL_DISPATCH;
char* PUERTO_KERNEL_INTERRUPT;
int ENTRADAS_TLB;
char* REEMPLAZO_TLB;
int ENTRADAS_CACHE;
char* REEMPLAZO_CACHE;
int RETARDO_CACHE;
t_log_level LOG_LEVEL;

char* identificador;

uint32_t PID;
uint32_t PC;

uint32_t tam_pagina;
uint32_t cant_niveles;
uint32_t cant_entradas_tabla;

bool interrupcion_pendiente = false;
bool desalojado_por_syscall = false; 
sem_t sem_interrupciones;

/************* FD - CONEXIONES *****************/

int fd_dispatch;
int fd_interrupt;
int fd_memoria;

/************* SEMAFOROS *************/

pthread_mutex_t mutex_interrupcion = PTHREAD_MUTEX_INITIALIZER;

#endif