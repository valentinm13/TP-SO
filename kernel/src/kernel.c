#include "../headers/kernel.h"

int main(int argc, char* argv[]) {
    inicializacion_kernel();
    iniciar_conexiones();
    terminar_programa(kernel_log,kernel_config);
    return 0; 
}
