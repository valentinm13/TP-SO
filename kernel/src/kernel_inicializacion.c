#include "../headers/kernel_inicializacion.h"

void inicializar_config_kernel(){
   kernel_config = crear_config("kernel");
   IP_MEMORIA = config_get_string_value(kernel_config,"IP_MEMORIA");
   PUERTO_MEMORIA = config_get_string_value(kernel_config,"PUERTO_MEMORIA");
   PUERTO_ESCUCHA_DISPATCH = config_get_string_value(kernel_config,"PUERTO_ESCUCHA_DISPATCH");
   PUERTO_ESCUCHA_INTERRUPT = config_get_string_value(kernel_config,"PUERTO_ESCUCHA_INTERRUPT");
   PUERTO_ESCUCHA_IO = config_get_string_value(kernel_config,"PUERTO_ESCUCHA_IO");
   ALGORITMO_PLANIFICACION = config_get_string_value(kernel_config,"ALGORITMO_PLANIFICACION");
   ALGORITMO_COLA_NEW = config_get_string_value(kernel_config,"ALGORITMO_COLA_NEW");
   ALFA = config_get_double_value(kernel_config,"ALFA");
   ESTIMACION_INICIAL = config_get_int_value(kernel_config,"ESTIMACION_INICIAL");
   TIEMPO_SUSPENSION = config_get_double_value(kernel_config,"TIEMPO_SUSPENSION");
   LOG_LEVEL = log_level_from_string(config_get_string_value(kernel_config,"LOG_LEVEL"));
}

void inicializar_log_kernel(){
    kernel_log = iniciar_logger("kernel.log","KERNEL",LOG_LEVEL);
}

void inicializacion_kernel(){
     inicializar_config_kernel();
     inicializar_log_kernel();
     CPUs = dictionary_create();
     IOs = dictionary_create();
     lista_PCBs = list_create();
}