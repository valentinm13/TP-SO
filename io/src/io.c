#include "../headers/io.h"

int main(int argc, char* argv[]) {
    identificador = inicializar_identificador(argc,argv,"IO");
    inicializacion_io();
    iniciar_conexion();
    terminar_programa(io_log,io_config);
    return 0;
}
