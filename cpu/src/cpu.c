#include "../headers/cpu.h"

int main(int argc, char* argv[]) {
    identificador = inicializar_identificador(argc, argv, "CPU");
    inicializacion_cpu();
    iniciar_conexiones();
    return 0;
}
