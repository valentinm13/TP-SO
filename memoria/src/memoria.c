#include "../headers/memoria.h"

int main(int argc, char* argv[]) {
    inicializacion_memoria();
    //iniciar_conexiones();
    t_list* instrucciones = parsear_instrucciones("proceso1");
    for (int i = 0; i < list_size(instrucciones); i++) {
        t_instruccion* inst = list_get(instrucciones, i);
        printf("Instrucción: %s\n", inst->codigo);
        for (int j = 0; inst->parametros[j] != NULL; j++) {
            printf("  Param %d: %s\n", j, inst->parametros[j]);
        }
    }

    destruir_lista_instrucciones(instrucciones);
    
    return 0;
}