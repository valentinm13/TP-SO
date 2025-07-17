#include "../headers/inicializacion_estructuras_planificacion.h"

void inicializar_estructuras_planificadores(){
    sem_init(&sem_procesos_ready,0,0);
    sem_init(&sem_cpus_libres,0,0);

    CPUs = dictionary_create();
    IOs = dictionary_create();

    cola_new = list_create();
    cola_ready = list_create();
    cola_blocked_io = list_create();
    cola_susp_ready = list_create();

    iniciar_planificador_corto_plazo();

    if(string_equals_ignore_case(ALGORITMO_CORTO_PLAZO,"SRT")){
        sem_init(&sem_planificador_srt,0,0);
        pthread_mutex_init(&mutex_procesos_srt, NULL);
        procesos_srt = queue_create();
        iniciar_planificador_SRT();
        log_debug(kernel_log, "Planificador SRT iniciado");
    }

    log_debug(kernel_log, "Estructuras de planificación inicializadas.");
}