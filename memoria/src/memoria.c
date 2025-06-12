#include "../headers/memoria.h"

int main(int argc, char* argv[]) {
    inicializacion_memoria();
    inicializar_estructuras_memoria();
    nuevo_proceso_en_memoria(0,72,"proceso1");
    memoria_write(8,"HOLACOMOp");
    char* val = memoria_read(8,8);
    log_info(memoria_log,"%s",val);
    //iniciar_conexiones();

    return 0;
}