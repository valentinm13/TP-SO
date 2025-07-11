#include "../headers/io_inicializacion.h"

void inicializar_config_io(){
   io_config = crear_config("io");
   IP_KERNEL= config_get_string_value(io_config,"IP_KERNEL");
   PUERTO_KERNEL = config_get_string_value(io_config,"PUERTO_KERNEL");
   LOG_LEVEL = log_level_from_string(config_get_string_value(io_config,"LOG_LEVEL"));
}

void inicializar_log_io(){

    char nombre_archivo[128];
    snprintf(nombre_archivo, sizeof(nombre_archivo), "io_%s.log", identificador);
    io_log = iniciar_logger(nombre_archivo,"IO",LOG_LEVEL);
}


void inicializacion_io(int argc, char* argv[]){
     inicializar_config_io();
     inicializar_log_io();
     identificador = inicializar_identificador(argc,argv,"IO");
}
