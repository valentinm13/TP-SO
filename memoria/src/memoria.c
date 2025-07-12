#include "../headers/memoria.h"

int main(int argc, char* argv[]) {
    path_config = NULL;
    
    if(argc > 1)
        path_config = argv[1];

    inicializacion_memoria();
    inicializar_estructuras_memoria();
    iniciar_conexiones();
    return 0;
}