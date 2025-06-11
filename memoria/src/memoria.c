#include "../headers/memoria.h"

int main(int argc, char* argv[]) {
    inicializacion_memoria();
    inicializar_estructuras_memoria();
    reservar_memoria_proceso(0,64,"proceso1"); // PID 0
    iniciar_conexiones();

    return 0;
}