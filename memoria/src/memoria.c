#include "../headers/memoria.h"

int main(int argc, char* argv[]) {
    inicializacion_memoria();
    inicializar_estructuras_memoria();
    // crear_proceso_en_memoria(0,72,"proceso1");
    log_trace(memoria_log, "Memoria inicializada con tamaño max por proceso de %d", calcular_tamanio_max_proceso());
    iniciar_conexiones();

    return 0;
}