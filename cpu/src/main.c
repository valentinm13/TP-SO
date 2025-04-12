#include <utils/hello.h>

int main(int argc, char* argv[]) {
    saludar("cpu");
    int fd_servidor = iniciar_servidor("4444");
    int fd_conexion = esperar_cliente(fd_servidor);
    
    free(fd_servidor);
    free(fd_conexion);
    return 0;
}
