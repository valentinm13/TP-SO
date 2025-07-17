#ifndef CPU_GESTOR_H
#define CPU_GESTOR_H

#include <math.h>
#include <stdint.h>
#include <semaphore.h>
#include "mmu.h"
#include "cpu_conexiones.h"
#include "utils/headers/configuracion.h"
#include "utils/headers/cliente.h"
#include "utils/headers/handshake.h"
#include "utils/headers/kernel-cpu.h"
#include "utils/headers/cpu-memoria.h"

extern t_config* cpu_config_base;
extern t_config* cpu_config;
extern char* path_config;

extern t_log* cpu_log;

extern char* IP_MEMORIA;
extern char* PUERTO_MEMORIA;
extern char* IP_KERNEL;
extern char* PUERTO_KERNEL_DISPATCH;
extern char* PUERTO_KERNEL_INTERRUPT;
extern int ENTRADAS_TLB;
extern char* REEMPLAZO_TLB;
extern int ENTRADAS_CACHE;
extern char* REEMPLAZO_CACHE;
extern int RETARDO_CACHE;
extern t_log_level LOG_LEVEL;

extern char* identificador;

extern uint32_t tam_pagina;
extern uint32_t cant_niveles;
extern uint32_t cant_entradas_tabla;

extern bool interrupcion_pendiente;
extern bool desalojado_por_syscall ;

extern uint32_t PID;
extern uint32_t PC;

extern int fd_dispatch;
extern int fd_interrupt;
extern int fd_memoria;

extern void iniciar_ciclo_instruccion();
extern bool cache_habilitada();
extern void iniciar_cache();
extern void iniciar_mmu();
extern uint32_t get_nro_pagina(uint32_t direccion_logica);

extern pthread_mutex_t mutex_interrupcion;

#endif