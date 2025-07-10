#include "../headers/kernel.h"

int main(int argc, char* argv[]) {
    path_config = NULL;
    
    if(argc >= 4)
        path_config = argv[3];

    inicializacion_kernel();

    inicializar_estructuras_planificadores();
    iniciar_planificador_corto_plazo(); 
    iniciar_conexiones();
    // probar_planificar_lp(); // PRUEBA EL PLANIFICADOR DESDE NEW A EXEC (SE DEBE CONECTAR CPUs para pasar a EXEC)
    //probar_io();

    if(argc >= 3){
        char* proceso_inicial_archivo = argv[1];
        uint32_t proceso_inicial_tamano = atoi(argv[2]);
        log_debug(kernel_log, "Proceso incial archivo %s, tamano %d", proceso_inicial_archivo, proceso_inicial_tamano);
        esperar_enter();
        syscall_INIT_PROC(proceso_inicial_archivo, proceso_inicial_tamano);
    }
    else
        log_debug(kernel_log, "No se pudo reconocer proceso inicial");

    sleep(999999); // Para que no se termine el programa y probar las funciones
    return 0; 
}

void iniciar_conexiones(){
    iniciar_conexion_io();
    iniciar_conexion_cpu();
}