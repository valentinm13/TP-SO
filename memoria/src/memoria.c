#include "../headers/memoria.h"

int main(int argc, char* argv[]) {
    inicializacion_memoria();
    inicializar_estructuras_memoria();
    crear_proceso_en_memoria(0,72,"proceso1");
    iniciar_conexiones();

    return 0;
}