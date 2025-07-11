#include "../headers/cpu.h"
#include <unistd.h>

int main(int argc, char* argv[]) {
    inicializacion_cpu(argc,argv);
    iniciar_conexiones();
    return 0;
}