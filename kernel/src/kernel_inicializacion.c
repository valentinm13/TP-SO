#include "../headers/kernel_inicializacion.h"

void inicializar_config_kernel(){
    kernel_config_base = crear_config("kernel");
    if(path_config != NULL)
        kernel_config = crear_config_puntual(path_config, "kernel");

    IP_MEMORIA = config_get_string(kernel_config, kernel_config_base, "IP_MEMORIA");
    PUERTO_MEMORIA = config_get_string(kernel_config, kernel_config_base, "PUERTO_MEMORIA");
    PUERTO_ESCUCHA_DISPATCH = config_get_string(kernel_config, kernel_config_base, "PUERTO_ESCUCHA_DISPATCH");
    PUERTO_ESCUCHA_INTERRUPT = config_get_string(kernel_config, kernel_config_base, "PUERTO_ESCUCHA_INTERRUPT");
    PUERTO_ESCUCHA_IO = config_get_string(kernel_config, kernel_config_base, "PUERTO_ESCUCHA_IO");
    ALGORITMO_PLANIFICACION = config_get_string(kernel_config, kernel_config_base, "ALGORITMO_PLANIFICACION");
    ALGORITMO_COLA_NEW = config_get_string(kernel_config, kernel_config_base, "ALGORITMO_COLA_NEW");
    ALFA = config_get_double(kernel_config, kernel_config_base, "ALFA");
    ESTIMACION_INICIAL = config_get_long(kernel_config, kernel_config_base, "ESTIMACION_INICIAL");
    TIEMPO_SUSPENSION = config_get_long(kernel_config, kernel_config_base, "TIEMPO_SUSPENSION");
    LOG_LEVEL = log_level_from_string(config_get_string(kernel_config, kernel_config_base, "LOG_LEVEL"));
}

void inicializar_log_kernel(){
    kernel_log = iniciar_logger("kernel.log","KERNEL",LOG_LEVEL);
}

void inicializacion_kernel(){
     inicializar_config_kernel();
     inicializar_log_kernel();
}