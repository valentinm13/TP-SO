#include "../headers/cpu_inicializacion.h"  

void inicializar_config_cpu(){
   char* nombre_config = string_from_format("cpu_%s", identificador);
   cpu_config = crear_config(nombre_config);
   free(nombre_config);

   IP_MEMORIA = config_get_string_value(cpu_config,"IP_MEMORIA");
   PUERTO_MEMORIA = config_get_string_value(cpu_config,"PUERTO_MEMORIA");
   IP_KERNEL = config_get_string_value(cpu_config,"IP_KERNEL");
   PUERTO_KERNEL_DISPATCH = config_get_string_value(cpu_config,"PUERTO_KERNEL_DISPATCH");
   PUERTO_KERNEL_INTERRUPT= config_get_string_value(cpu_config,"PUERTO_KERNEL_INTERRUPT");
   ENTRADAS_TLB = config_get_int_value(cpu_config,"ENTRADAS_TLB");
   REEMPLAZO_TLB = config_get_string_value(cpu_config,"REEMPLAZO_TLB");
   ENTRADAS_CACHE = config_get_int_value(cpu_config,"ENTRADAS_CACHE");
   REEMPLAZO_CACHE = config_get_string_value(cpu_config,"REEMPLAZO_CACHE");
   RETARDO_CACHE = config_get_int_value(cpu_config,"RETARDO_CACHE");
   LOG_LEVEL = log_level_from_string(config_get_string_value(cpu_config,"LOG_LEVEL"));
}

void inicializar_log_cpu(){
    char nombre_archivo[128];
    snprintf(nombre_archivo, sizeof(nombre_archivo), "cpu_%s.log", identificador);

    cpu_log = iniciar_logger(nombre_archivo, "CPU", LOG_LEVEL);
}

void inicializacion_cpu(int argc, char* argv[]){
    identificador = inicializar_identificador(argc, argv, "CPU");
    inicializar_config_cpu();
    inicializar_log_cpu();
    
    PID = -1;
    PC = -1;
    interrupcion_pendiente = false;

    iniciar_mmu();
    if(cache_habilitada())
        iniciar_cache();
}