#include "../headers/memoria_inicializacion.h"

void inicializar_config_memoria(){
    memoria_config_base = crear_config("memoria");
    if(path_config != NULL){
        memoria_config = crear_config_puntual(path_config, "memoria");
    }

   PUERTO_ESCUCHA = config_get_string(memoria_config, memoria_config_base,"PUERTO_ESCUCHA");
   TAM_MEMORIA = config_get_int(memoria_config, memoria_config_base,"TAM_MEMORIA");
   TAM_PAGINA = config_get_int(memoria_config, memoria_config_base,"TAM_PAGINA");
   ENTRADAS_POR_TABLA = config_get_int(memoria_config, memoria_config_base,"ENTRADAS_POR_TABLA");
   CANTIDAD_NIVELES = config_get_int(memoria_config, memoria_config_base,"CANTIDAD_NIVELES");
   RETARDO_MEMORIA =  config_get_int(memoria_config, memoria_config_base,"RETARDO_MEMORIA");
   PATH_SWAPFILE = config_get_string(memoria_config, memoria_config_base,"PATH_SWAPFILE");
   RETARDO_SWAP =  config_get_int(memoria_config, memoria_config_base,"RETARDO_SWAP");
   DUMP_PATH = config_get_string(memoria_config, memoria_config_base,"DUMP_PATH");
   LOG_LEVEL = log_level_from_string(config_get_string(memoria_config, memoria_config_base,"LOG_LEVEL"));;
   PATH_INSTRUCCIONES = config_get_string(memoria_config, memoria_config_base,"PATH_INSTRUCCIONES");
   SWAP_ADMINISTRADO = config_get_string(memoria_config, memoria_config_base,"SWAP_ADMINISTRADO");
}

void inicializar_log_memoria(){
    memoria_log = iniciar_logger("memoria.log","MEMORIA",LOG_LEVEL);
}

void inicializacion_memoria(){
    inicializar_config_memoria();
    inicializar_log_memoria();
}