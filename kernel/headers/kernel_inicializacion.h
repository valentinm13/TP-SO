#ifndef KERNEL_INICIALIZACION_H
#define KERNEL_INICIALIZACION_H

#include "syscalls.h"

void inicializar_config_kernel();
void inicializar_log_kernel();
void inicializacion_kernel(int argc, char* argv[]);
void recibir_proceso_inicial(int argc, char* argv[]);

typedef struct {
    char* filename;
    uint32_t tamanio;
}args_proceso_inicial;

args_proceso_inicial* recibir_args_de_proceso_inicial(char* argv[]);
void* esperar_enter_para_iniciar_proceso(void* args);
args_proceso_inicial* iniciar_args_proceso_inicial(char* argv[]);
void cerrar_servidores_de_escucha_cpu();



#endif