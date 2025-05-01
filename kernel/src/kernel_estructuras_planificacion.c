#include "../headers/kernel_estructuras_planificacion.h"

void inicializar_estructuras_planificadores(){
    sem_init(&sem_planificador_listo, 0, 0); // 0 = inicialmente bloqueado
    sem_init(&sem_procesos_pendientes,0,0);


    cola_new = list_create();
    cola_ready = list_create();
    cola_blocked = list_create();
    cola_susp_blocked = list_create();
    cola_susp_ready = list_create();


    log_debug(kernel_log, "Estructuras de planificación inicializadas.");
}