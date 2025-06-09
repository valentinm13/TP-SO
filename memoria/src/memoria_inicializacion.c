#include "../headers/memoria_inicializacion.h"

void inicializar_config_memoria(){
   memoria_config = crear_config("memoria");
   PUERTO_ESCUCHA = config_get_string_value(memoria_config,"PUERTO_ESCUCHA");
   TAM_MEMORIA = config_get_int_value(memoria_config,"TAM_MEMORIA");
   TAM_PAGINA = config_get_int_value(memoria_config,"TAM_PAGINA");
   ENTRADAS_POR_TABLA = config_get_int_value(memoria_config,"ENTRADAS_POR_TABLA");
   CANTIDAD_NIVELES = config_get_int_value(memoria_config,"CANTIDAD_NIVELES");
   RETARDO_MEMORIA =  config_get_int_value(memoria_config,"RETARDO_MEMORIA");
   PATH_SWAPFILE = config_get_string_value(memoria_config,"PATH_SWAPFILE");
   RETARDO_SWAP =  config_get_int_value(memoria_config,"RETARDO_SWAP");
   DUMP_PATH = config_get_string_value(memoria_config,"DUMP_PATH");
   LOG_LEVEL = log_level_from_string(config_get_string_value(memoria_config,"LOG_LEVEL"));
   MAX_MEMORIA_MOCK = config_get_int_value(memoria_config,"MEMORIA_MOCK");
   PATH_INSTRUCCIONES = config_get_string_value(memoria_config,"PATH_INSTRUCCIONES");
}

void inicializar_log_memoria(){
    memoria_log = iniciar_logger("memoria.log","MEMORIA",LOG_LEVEL);
}

void inicializacion_memoria(){
    inicializar_config_memoria();
    inicializar_log_memoria();
    MEMORIA_MOCK = list_create();
}