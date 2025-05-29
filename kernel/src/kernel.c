#include "../headers/kernel.h"

int main(int argc, char* argv[]) {
    inicializacion_kernel();
    inicializar_estructuras_planificadores();
    iniciar_planificador_corto_plazo(); 
    iniciar_conexiones();
    probar_planificar_lp(); // PRUEBA EL PLANIFICADOR DESDE NEW A EXEC (SE DEBE CONECTAR CPUs para pasar a EXEC)
    //probar_io();

    sleep(999999); // Para que no se termine el programa y probar las funciones
    return 0; 
}

void iniciar_conexiones(){
    iniciar_conexion_io();
    iniciar_conexion_cpu();
}