#include "../headers/cpu.h"
#include <unistd.h>

int main(int argc, char* argv[]) {
    path_config = NULL;
    
    if(argc > 2)
        path_config = argv[2];

    identificador = inicializar_identificador(argc, argv, "CPU");
    printf("%s",identificador);
    inicializacion_cpu();
    iniciar_conexiones();
    return 0;
}