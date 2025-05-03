// #include "../headers/planificador_corto.h"

// void* iniciar_planificador_corto_plazo(void* _) {
//     while (1) {
//         sem_wait(&sem_procesos_ready);
//         sem_wait(&sem_cpus_libres);

//         t_pcb* proceso = elegir_proceso_ready(); // depende del algoritmo
//         t_cpu* cpu = obtener_cpu_libre();  // obtiene la primera que encuentra

//         asignar_proceso_a_cpu(cpu, proceso); // lo remueve de READY, lo envía
//     }
// } 

// void iniciar_planificador_a_corto_plazo_SRT(){
//      while (1) {
//         sem_wait(&sem_procesos_ready);

//         t_pcb* proceso = elegir_proceso_ready(); // depende del algoritmo
//         t_cpu* cpu = obtener_cpu_libre();  // obtiene la primera que encuentra
//         if (cpu == NULL){
//             cpu = buscar_cpu_para_desalojar(candidato);
//             if(cpu == NULL){
//                 ?????

//             }
//             else{
//                 enviar_interrupcion(cpu_elegida->fd); // mecanismo de interrupción y debo esperar a que la CPU me devuelva el proceso en ejecucion actual y que la marque como libre.
//                 PROBLEMA AQUI
//                 asignar_proceso_a_cpu(cpu, pcb);

//             }
//         }
//         else{
//             asignar_proceso_a_cpu(cpu, pcb); // lo remueve de READY, lo envía 
//         }
//     }

// }

// t_cpu* buscar_cpu_para_desalojar(t_pcb* nuevo) {
//     for (int i = 0; i < list_size(lista_cpus); i++) {
//         t_cpu* cpu = list_get(lista_cpus, i);
//         if (!cpu->libre && cpu->conectada && cpu->proceso_ejecutando) {
//             t_pcb* actual = cpu->proceso_ejecutando;
//             double rafaga_restante = actual->estimacion_rafaga - tiempo_en_ejecucion(actual);

//             if (nuevo->estimacion_rafaga < rafaga_restante) {
//                 return cpu; // corta acá, apenas encuentra una CPU válida
//             }
//         }
//     }

//     return NULL; // no se encontró ninguna para desalojar
// }
