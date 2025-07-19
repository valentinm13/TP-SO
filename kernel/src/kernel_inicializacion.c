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
    ALGORITMO_CORTO_PLAZO = config_get_string(kernel_config, kernel_config_base, "ALGORITMO_CORTO_PLAZO");
    ALGORITMO_INGRESO_A_READY = config_get_string(kernel_config, kernel_config_base, "ALGORITMO_INGRESO_A_READY");
    ALFA = config_get_double(kernel_config, kernel_config_base, "ALFA");
    ESTIMACION_INICIAL = config_get_long(kernel_config, kernel_config_base, "ESTIMACION_INICIAL");
    TIEMPO_SUSPENSION = config_get_long(kernel_config, kernel_config_base, "TIEMPO_SUSPENSION");
    LOG_LEVEL = log_level_from_string(config_get_string(kernel_config, kernel_config_base, "LOG_LEVEL"));
}

void inicializar_log_kernel(){
    kernel_log = iniciar_logger("kernel.log","KERNEL",LOG_LEVEL);
}

void inicializacion_kernel(int argc, char* argv[]){
    path_config = NULL;
    
    if(argc >= 4)
        path_config = argv[3];

    inicializar_config_kernel();
    inicializar_log_kernel();
    recibir_proceso_inicial(argc,argv);
}

void recibir_proceso_inicial(int argc, char* argv[]){
    if(argc >= 2){
        args_proceso_inicial* proceso_inicial = recibir_args_de_proceso_inicial(argv);
        pthread_t hilo;
        pthread_create(&hilo, NULL, esperar_enter_para_iniciar_proceso,proceso_inicial);
        pthread_detach(hilo);
        return;
    }
    log_debug(kernel_log, "No se pudo reconocer proceso inicial");
}


args_proceso_inicial* recibir_args_de_proceso_inicial(char* argv[]){
    char* proceso_inicial_archivo = argv[1];
    uint32_t proceso_inicial_tamanio = atoi(argv[2]);
    log_debug(kernel_log, "Proceso incial archivo %s, tamano %d", proceso_inicial_archivo, proceso_inicial_tamanio);

    args_proceso_inicial* proceso_inicial = iniciar_args_proceso_inicial(argv);
    return proceso_inicial;

}

void* esperar_enter_para_iniciar_proceso(void* args) {
    args_proceso_inicial* proceso_inicial = (args_proceso_inicial*) args;
    esperar_enter();
    cerrar_servidores_de_escucha_cpu();
    syscall_INIT_PROC(proceso_inicial->filename, proceso_inicial->tamanio);
    free(proceso_inicial);
    return NULL;
}

args_proceso_inicial* iniciar_args_proceso_inicial(char* argv[]){
    args_proceso_inicial* proceso_inicial = malloc(sizeof(args_proceso_inicial));
    if (!proceso_inicial) {
        log_error(kernel_log, "Fallo al reservar memoria para proceso inicial");
        exit(EXIT_FAILURE);
    }
    proceso_inicial->filename = argv[1];
    proceso_inicial->tamanio = atoi(argv[2]);
    return proceso_inicial;
}

void cerrar_servidores_de_escucha_cpu(){
    shutdown(fd_escucha_cpu_dispatch, SHUT_RD);
    shutdown(fd_escucha_cpu_interrupt, SHUT_RD);
    liberar_conexion(fd_escucha_cpu_dispatch);
    liberar_conexion(fd_escucha_cpu_interrupt);
}