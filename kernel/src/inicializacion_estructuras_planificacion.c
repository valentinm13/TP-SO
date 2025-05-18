// #include "../headers/inicializacion_estructuras_planificacion.h"
// #include "../headers/kernel_funciones.h"

// void inicializar_estructuras_planificadores(){
//     sem_init(&sem_planificador_listo, 0, 0); // 0 = inicialmente bloqueado
//     sem_init(&sem_procesos_pendientes,0,0);
//     sem_init(&sem_procesos_ready,0,0);
//     sem_init(&sem_cpus_libres,0,0);

//     lista_PCBs = list_create();
//     CPUs = dictionary_create();
//     IOs = dictionary_create();

//     // PRUEBA PARA PROBAR EL PLANIFICADOR A CORTO PLAZO
//     // agregar_cpu("CPU1",1,2);
//     // agregar_cpu("CPU2",3,4);
//     // agregar_cpu("CPU3",5,6);

//     cola_new = list_create();
//     cola_ready = list_create();
//     cola_blocked_io = list_create();
//     cola_susp_blocked = list_create();
//     cola_susp_ready = list_create();


//     log_debug(kernel_log, "Estructuras de planificación inicializadas.");
// }