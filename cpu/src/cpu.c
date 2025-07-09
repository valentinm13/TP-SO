#include "../headers/cpu.h"
#include <unistd.h>

int main(int argc, char* argv[]) {
    char opt;
    path_config = NULL;

    while ((opt = getopt(argc, argv, "c:")) != -1) {
        switch (opt) {
            case 'c':
                path_config = optarg;
            break;
            default:
                fprintf(stderr, "Parametro no reconocido: %c\n", opt);
                exit(EXIT_FAILURE);
        }
    }

    identificador = inicializar_identificador(argc, argv, "CPU");
    printf("%s",identificador);
    inicializacion_cpu();
    iniciar_conexiones();
    return 0;
}