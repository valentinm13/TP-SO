#include "../headers/planificador_a_corto_plazo.h"

void iniciar_planificador_corto_plazo(){
    pthread_t hilo_planificador;
    pthread_create(&hilo_planificador, NULL, planificador_corto_plazo, NULL);
    pthread_detach(hilo_planificador);
}

void* planificador_corto_plazo(void* _) {
    while (1) {
        sem_wait(&sem_procesos_ready);
        if (!string_equals_ignore_case(ALGORITMO_PLANIFICACION, "SRT"))
            sem_wait(&sem_cpus_libres); // En SRT puede que haya que desalojar, no esperar CPU libre

        pthread_mutex_lock(&mutex_cola_ready);
        t_pcb* proceso = elegir_proceso_ready();
        t_cpu* cpu = obtener_cpu_libre();

        if (cpu == NULL) {
            cpu = buscar_cpu_victima(proceso);
            if (cpu != NULL) {
                log_trace(kernel_log, "Se envia interrupcion a CPU[%s]",cpu->id);
                enviar_interrupion(cpu->fd_interrupt);
            }
            else{
                log_trace(kernel_log, "No hay CPU disponible ni víctima válida. Reintentando...");
                pthread_mutex_unlock(&mutex_cola_ready);
                sem_post(&sem_procesos_ready); // Libero para que se vuelva a intentar
                continue;
            }
        }

        enviar_proceso_a_cpu(cpu, proceso);
        pthread_mutex_unlock(&mutex_cola_ready);
    }
}

t_pcb* elegir_proceso_ready() {
    if (string_equals_ignore_case(ALGORITMO_PLANIFICACION, "FIFO") ) {
        return list_get(cola_ready, 0);
    }
    else if (string_equals_ignore_case(ALGORITMO_PLANIFICACION, "SJF") || string_equals_ignore_case(ALGORITMO_PLANIFICACION, "SRT") ) {
        ordenar_cola_por_rafaga(cola_ready);
        t_pcb* proceso = list_get(cola_ready,0);
        log_info(kernel_log,"Proceso PID:%d - Rafaga:%f",proceso->pid,proceso->rafaga_estimada);
        return proceso;
    }
    return NULL;
}


void enviar_proceso_a_cpu(t_cpu* cpu, t_pcb* proceso){ 
    if(cpu != NULL){
        list_remove_element(cola_ready, proceso); // remueve el puntero exacto
        sem_wait(&cpu->sem_cpu);
        cpu->estado = OCUPADO;
        cpu->proceso_actual = proceso;
        cambiar_de_estado(proceso, EXEC);
        enviar_proceso_a_ejecutar(proceso->pid,proceso->pc, cpu->fd_dispatch);
        log_trace(kernel_log, "Proceso <%d> asignado a CPU [%s]", proceso->pid, cpu->id);
        return;
    }
    sem_post(&sem_procesos_ready); // No se envio ningun proceso
}

t_cpu* obtener_cpu_libre() {
    pthread_mutex_lock(&mutex_cpus);
    t_list* cpus = dictionary_elements(CPUs);

    t_cpu* cpu_libre = NULL;
    for (int i = 0; i < list_size(cpus); i++) {
        t_cpu* cpu = list_get(cpus, i);
        if (cpu->estado == LIBRE) {
            cpu_libre = cpu;
            break;
        }
    }

    list_destroy(cpus); // liberar lista auxiliar
    pthread_mutex_unlock(&mutex_cpus);
    return cpu_libre;
}



t_cpu* buscar_cpu_victima(t_pcb* proceso){
    t_list* lista_cpus = dictionary_elements(CPUs);
    bool es_mayor_la_rafaga_del_proceso(void* ptr){
        t_cpu* cpu = (t_cpu*) ptr;
        return proceso->rafaga_estimada < cpu->proceso_actual->rafaga_estimada - temporal_gettime(cpu->proceso_actual->cronometro_actual);
    }
    return list_find(lista_cpus,es_mayor_la_rafaga_del_proceso);
}