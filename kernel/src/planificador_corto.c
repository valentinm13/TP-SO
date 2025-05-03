#include "../headers/planificador_corto.h"

void iniciar_planificador_corto_plazo(){
    pthread_t hilo_planificador;
    pthread_create(&hilo_planificador, NULL, planificador_corto_plazo, NULL);
    pthread_detach(hilo_planificador);
}

void* planificador_corto_plazo(void* _) {
    while (1) {
        sem_wait(&sem_procesos_ready);
        sem_wait(&sem_cpus_libres);

        pthread_mutex_lock(&mutex_cola_ready);
        t_pcb* proceso = elegir_proceso_ready();

        pthread_mutex_lock(&mutex_cpus);
        t_cpu* cpu = obtener_cpu_libre();
        pthread_mutex_unlock(&mutex_cpus);

        enviar_proceso_a_cpu(cpu, proceso);
        pthread_mutex_unlock(&mutex_cola_ready);
    }
} 

t_pcb* elegir_proceso_ready(){
    if (strcmp(ALGORITMO_PLANIFICACION, "FIFO") == 0) {
        return list_get(cola_ready, 0);
    }
    else if (strcmp(ALGORITMO_PLANIFICACION, "SJF") == 0) {
        list_sort(cola_ready, comparar_por_rafaga);
        return list_get(cola_ready, 0);
    }
    return NULL;
}

bool comparar_por_rafaga(void* a, void* b) {
    t_pcb* pcb_a = (t_pcb*)a;
    t_pcb* pcb_b = (t_pcb*)b;
    return pcb_a->rafaga_estimada < pcb_b->rafaga_estimada;
}

void enviar_proceso_a_cpu(t_cpu* cpu, t_pcb* proceso){
    list_remove_element(cola_ready, proceso); // remueve el puntero exacto
    //pthread_mutex_lock(&mutex_cpus);
    cpu->estado = OCUPADO;
    cpu->proceso_actual = proceso;
    //pthread_mutex_unlock(&mutex_cpus);

    cambiar_de_estado(proceso, EXEC);
    log_debug(kernel_log, "Proceso <%d> asignado a CPU [%s]", proceso->pid, cpu->id);
    // enviar a CPU por socket (por ahora omitido en esta prueba)
}

t_cpu* obtener_cpu_libre(){
    for (int i = 0; i < list_size(lista_CPUs); i++) {
        t_cpu* cpu = list_get(lista_CPUs, i);
        if (cpu->estado == LIBRE) {
            return cpu;
        }
    }
    return NULL;
}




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
