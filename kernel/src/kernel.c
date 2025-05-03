#include "../headers/kernel.h"

int main(int argc, char* argv[]) {
    inicializacion_kernel();
    inicializar_estructuras_planificadores();
    // PARA PLANIFICADOR LARGO PLAZO VERSION 1
    // pthread_t hilo_planificador_largo_plazo;
    // pthread_create(&hilo_planificador_largo_plazo, NULL, (void*)iniciar_planificador_a_largo_plazo, NULL);
    // pthread_detach(hilo_planificador_largo_plazo);
    // sem_wait(&sem_planificador_listo);
    iniciar_planificador_corto_plazo();
    probar_planificar_lp();

    // Comentado para probar planificador 
    // iniciar_conexiones();
    // terminar_programa(kernel_log,kernel_config);
    sleep(999999); // Para que no se termine el programa y probar las funciones
    return 0; 
}