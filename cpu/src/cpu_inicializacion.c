#include "../headers/cpu_inicializacion.h"  

void inicializar_config_cpu(){
    cpu_config_base = crear_config("cpu");
    if(path_config != NULL){
        char* nombre_config = string_from_format("cpu_%s", identificador);
        cpu_config = crear_config_puntual(path_config, nombre_config);
        free(nombre_config);
    }

    IP_MEMORIA = config_get_string(cpu_config, cpu_config_base, "IP_MEMORIA");
    PUERTO_MEMORIA = config_get_string(cpu_config, cpu_config_base,"PUERTO_MEMORIA");
    IP_KERNEL = config_get_string(cpu_config, cpu_config_base,"IP_KERNEL");
    PUERTO_KERNEL_DISPATCH = config_get_string(cpu_config, cpu_config_base,"PUERTO_KERNEL_DISPATCH");
    PUERTO_KERNEL_INTERRUPT= config_get_string(cpu_config, cpu_config_base,"PUERTO_KERNEL_INTERRUPT");
    ENTRADAS_TLB = config_get_int(cpu_config, cpu_config_base,"ENTRADAS_TLB");
    REEMPLAZO_TLB = config_get_string(cpu_config, cpu_config_base,"REEMPLAZO_TLB");
    ENTRADAS_CACHE = config_get_int(cpu_config, cpu_config_base,"ENTRADAS_CACHE");
    REEMPLAZO_CACHE = config_get_string(cpu_config, cpu_config_base,"REEMPLAZO_CACHE");
    RETARDO_CACHE = config_get_int(cpu_config, cpu_config_base,"RETARDO_CACHE");
    LOG_LEVEL = log_level_from_string(config_get_string(cpu_config, cpu_config_base,"LOG_LEVEL"));
}

void inicializar_log_cpu(){
    char* nombre = string_from_format("cpu_%s.log", identificador);
    cpu_log = iniciar_logger(nombre, "CPU", LOG_LEVEL);
    free(nombre);
}

void inicializacion_cpu(int argc, char* argv[]){
    identificador = inicializar_identificador(argc, argv, "CPU");
    inicializar_config_cpu();
    inicializar_log_cpu();

    path_config = NULL;
    if(argc > 2)
        path_config = argv[2];
    
    PID = -1;
    PC = -1;
    interrupcion_pendiente = false;

    iniciar_mmu();
    if(cache_habilitada())
        iniciar_cache();
}