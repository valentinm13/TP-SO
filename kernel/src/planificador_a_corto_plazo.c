#include "../headers/planificador_a_corto_plazo.h"

int ultimo_cpu_usado = 0;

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

        t_cpu* cpu = obtener_cpu_libre();
        t_pcb* proceso = elegir_proceso_ready();
        enviar_proceso_a_cpu(cpu, proceso);

        pthread_mutex_unlock(&mutex_cola_ready);
    }
}

t_pcb* elegir_proceso_ready() {
    if (string_equals_ignore_case(ALGORITMO_CORTO_PLAZO, "FIFO") ) {
        return list_get(cola_ready, 0);
    }
    else if (string_equals_ignore_case(ALGORITMO_CORTO_PLAZO, "SJF") || string_equals_ignore_case(ALGORITMO_CORTO_PLAZO, "SRT") ) {
        ordenar_cola_por_rafaga(cola_ready);
        t_pcb* proceso = list_get(cola_ready,0);
        log_info(kernel_log,"Proceso <%d> - Rafaga:%f",proceso->pid,proceso->rafaga_estimada);
        return proceso;
    }
    return NULL;
}


void enviar_proceso_a_cpu(t_cpu* cpu, t_pcb* proceso){ 
    if(cpu != NULL){
        list_remove_element(cola_ready, proceso); // remueve el puntero exacto
        ocupar_cpu(cpu,proceso);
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
    for (int i = ultimo_cpu_usado; i < list_size(cpus); i=(i + 1) % list_size(cpus)) {
        t_cpu* cpu = list_get(cpus, i);
        if (cpu->estado == LIBRE) {
            cpu_libre = cpu;
            ultimo_cpu_usado = (i + 1) % list_size(cpus);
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
        return proceso->rafaga_estimada < (cpu->proceso_actual->rafaga_estimada - temporal_gettime(cpu->proceso_actual->cronometro_actual));
    }
    return list_find(lista_cpus,es_mayor_la_rafaga_del_proceso);
}

void aplicar_algoritmo_SRT_desalojo(t_pcb* proceso) {
    ordenar_cola_por_rafaga(cola_ready);
    t_pcb* proceso_mas_corto = list_get(cola_ready, 0);

    // Si el proceso no es el más corto, no corresponde interrumpir a nadie
    if (proceso != proceso_mas_corto) {
        sem_post(&sem_procesos_ready);
        return;
    }

    // El proceso sí es el más corto → intentamos ejecutarlo
    t_cpu* cpu = obtener_cpu_libre();

    // Si hay una CPU libre, el planificador se encargará
    if (cpu != NULL) {
        sem_post(&sem_procesos_ready);
        return;
    }

    // Si no hay CPU libre, buscar una víctima para desalojo
    cpu = buscar_cpu_victima(proceso);

    if (cpu == NULL) {
        log_debug(kernel_log, "No hay CPU disponible ni víctima válida.");
        sem_post(&sem_procesos_ready);
        return;
    }

    // Desalojo por SRT
    log_debug(kernel_log, "Proceso <%d> - Rafaga:%f - Desaloja", proceso->pid, proceso->rafaga_estimada);
    log_info(kernel_log, "Se envia interrupcion a CPU[%s]", cpu->id);
    enviar_interrupion(cpu->fd_interrupt);
    enviar_proceso_a_cpu(cpu, proceso);
}
