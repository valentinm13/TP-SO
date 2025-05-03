#include "../headers/memoria.h"

int memoria_mock = 1200;

int main(int argc, char* argv[]) {
    inicializacion_memoria();
    iniciar_conexiones();

    return 0;
}

int memoria_disponible(){
    return memoria_mock;
}