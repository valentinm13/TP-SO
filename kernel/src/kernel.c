#include "../headers/kernel.h"

int main(int argc, char* argv[]) {
    inicializacion_kernel(argc,argv);
    inicializar_estructuras_planificadores();
    iniciar_planificador_corto_plazo(); 
    iniciar_conexiones();
    return 0; 
}

void iniciar_conexiones(){
    iniciar_conexion_cpu();
    iniciar_conexion_io();
}