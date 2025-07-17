#include "../headers/planificador_a_corto_plazo.h"

int ultimo_cpu_usado = 0;

void iniciar_planificador_corto_plazo()
{
    pthread_t hilo_planificador_cp;
    pthread_create(&hilo_planificador_cp, NULL, planificador_corto_plazo, NULL);
    pthread_detach(hilo_planificador_cp);
}

void *planificador_corto_plazo(void *_)
{
    while (1)
    {
        sem_wait(&sem_procesos_ready);
        sem_wait(&sem_cpus_libres);

        pthread_mutex_lock(&mutex_cola_ready);

        t_cpu *cpu = obtener_cpu_libre();

        if (cpu == NULL)
        {
            sem_post(&sem_procesos_ready);
            pthread_mutex_unlock(&mutex_cola_ready);
            continue;
        }

        t_pcb *proceso = elegir_proceso_ready();

        enviar_proceso_a_cpu(cpu, proceso);

        pthread_mutex_unlock(&mutex_cola_ready);
    }
}

t_pcb *elegir_proceso_ready()
{
    if (string_equals_ignore_case(ALGORITMO_CORTO_PLAZO, "FIFO"))
    {
        return list_get(cola_ready, 0);
    }
    else if (string_equals_ignore_case(ALGORITMO_CORTO_PLAZO, "SJF") || string_equals_ignore_case(ALGORITMO_CORTO_PLAZO, "SRT"))
    {
        ordenar_cola_por_rafaga(cola_ready);
        t_pcb *proceso = list_get(cola_ready, 0);
        return proceso;
    }
    return NULL;
}

void enviar_proceso_a_cpu(t_cpu *cpu, t_pcb *proceso)
{
    if (cpu != NULL)
    {
        list_remove_element(cola_ready, proceso); // remueve el puntero exacto
        ocupar_cpu(cpu, proceso);
        pthread_mutex_lock(&proceso->mutex_estado);
        cambiar_de_estado(proceso, EXEC,false);
        pthread_mutex_unlock(&proceso->mutex_estado);
        enviar_proceso_a_ejecutar(proceso->pid, proceso->pc, cpu->fd_dispatch);
        log_trace(kernel_log, "Proceso <%d> - Rafaga: %f - asignado a CPU [%s]", proceso->pid,proceso->rafaga_estimada, cpu->id);
        return;
    }
    sem_post(&sem_procesos_ready); // No se envio ningun proceso
}

t_cpu *obtener_cpu_libre()
{
    // Obtener una copia segura de la lista de CPUs
    pthread_mutex_lock(&mutex_cpus);
    t_list *cpus = dictionary_elements(CPUs);
    pthread_mutex_unlock(&mutex_cpus);

    int cantidad_cpus = list_size(cpus);
    t_cpu *cpu_libre = NULL;

    for (int offset = 0; offset < cantidad_cpus; offset++)
    {
        int index = (ultimo_cpu_usado + offset) % cantidad_cpus;
        t_cpu *cpu = list_get(cpus, index);
        if (cpu == NULL)
            continue;

        pthread_mutex_lock(&cpu->mutex_cpu_individual);
        if (cpu->estado == LIBRE)
        {
            cpu_libre = cpu;
            ultimo_cpu_usado = (index + 1) % cantidad_cpus;
            pthread_mutex_unlock(&cpu->mutex_cpu_individual);
            break;
        }
        pthread_mutex_unlock(&cpu->mutex_cpu_individual);
    }

    list_destroy(cpus);
    return cpu_libre;
}

t_cpu *buscar_cpu_victima(t_pcb *proceso)
{

    pthread_mutex_lock(&mutex_cpus);
    t_list *lista_cpus = dictionary_elements(CPUs);
    pthread_mutex_unlock(&mutex_cpus);

    bool es_mayor_la_rafaga_del_proceso(void *ptr)
    {
        t_cpu *cpu = (t_cpu *)ptr;
        if (cpu == NULL)
            return false;
        pthread_mutex_lock(&cpu->mutex_cpu_individual);

        if (cpu->estado != OCUPADO || cpu->proceso_actual == NULL || cpu->proceso_actual->cronometro_actual == NULL || cpu->proceso_pendiente != NULL )
        {
            pthread_mutex_unlock(&cpu->mutex_cpu_individual);
            return false;
        }
        pthread_mutex_lock(&cpu->proceso_actual->mutex_estado);
        detener_cronometro_de_proceso_en_exec(cpu->proceso_actual);
        double rafaga_restante_cpu = cpu->proceso_actual->rafaga_estimada - temporal_gettime(cpu->proceso_actual->cronometro_actual);
        log_trace(kernel_log,"Rafaga de proceso<%d> ejecutando CPU[%s]:%f - Rafaga de proceso<%d> buscando desalojar:%f",cpu->proceso_actual->pid,cpu->id,rafaga_restante_cpu,proceso->pid,proceso->rafaga_estimada);
        bool resultado = proceso->rafaga_estimada < rafaga_restante_cpu;
        if(!resultado){
            reanudar_cronometro_de_proceso_en_exec(cpu->proceso_actual);
        }
        pthread_mutex_unlock(&cpu->proceso_actual->mutex_estado);
        pthread_mutex_unlock(&cpu->mutex_cpu_individual);
        return resultado;
    }

    t_cpu *cpu_victima = list_find(lista_cpus, es_mayor_la_rafaga_del_proceso);
    list_destroy(lista_cpus);
    return cpu_victima;
}



// Planificador SRT 

void iniciar_planificador_SRT(){
    pthread_t hilo_planificador_srt;
    pthread_create(&hilo_planificador_srt, NULL, algoritmo_SRT, NULL);
    pthread_detach(hilo_planificador_srt);
}

void* algoritmo_SRT(void *_){
    while(1){
        sem_wait(&sem_planificador_srt);

        // Obtener el proceso que activó el planificador
        pthread_mutex_lock(&mutex_procesos_srt);
        if (queue_is_empty(procesos_srt)) {
            pthread_mutex_unlock(&mutex_procesos_srt);
            continue;
        }
        t_pcb* proceso = queue_pop(procesos_srt);
        pthread_mutex_unlock(&mutex_procesos_srt);

        // Ordenar cola ready y verificar si este proceso es el más corto
        pthread_mutex_lock(&mutex_cola_ready);
        ordenar_cola_por_rafaga(cola_ready);
        t_pcb *proceso_mas_corto = list_get(cola_ready, 0);

        // Si el proceso no es el más corto, no corresponde interrumpir a nadie
        if (proceso != proceso_mas_corto)
        {
            log_debug(kernel_log, "PID <%d> - Rafaga:%f - No era el proceso mas corto en READY", proceso->pid, proceso->rafaga_estimada);
            sem_post(&sem_procesos_ready);
            pthread_mutex_unlock(&mutex_cola_ready);
            continue;
        }
        // El proceso sí es el más corto → intentamos ejecutarlo
        t_cpu *cpu = obtener_cpu_libre();

        // Si hay una CPU libre, el planificador se encargará
        if (cpu != NULL)
        {
            log_debug(kernel_log, "PID <%d> - Rafaga:%f - Es el proceso mas corto en READY pero Hay CPU LIBRE", proceso->pid, proceso->rafaga_estimada);
            sem_post(&sem_procesos_ready);
            pthread_mutex_unlock(&mutex_cola_ready);
            continue;
        }

        // Si no hay CPU libre, buscar una víctima para desalojo
        cpu = buscar_cpu_victima(proceso);
        if (cpu == NULL)
        {
            log_debug(kernel_log, "PID <%d> - Rafaga:%f - No hay CPU disponible ni víctima válida.", proceso->pid, proceso->rafaga_estimada);
            sem_post(&sem_procesos_ready);
            pthread_mutex_unlock(&mutex_cola_ready);
            continue;
        }
        pthread_mutex_lock(&cpu->mutex_cpu_individual);
        cpu->proceso_pendiente = proceso;
        pthread_mutex_unlock(&cpu->mutex_cpu_individual);
        // Desalojo por SRT
        log_debug(kernel_log, "Proceso <%d> - Rafaga:%f - Desaloja", proceso->pid, proceso->rafaga_estimada);
        log_trace(kernel_log, "Se envia interrupcion a CPU[%s]- FD[%d]", cpu->id, cpu->fd_interrupt);
        enviar_interrupion(cpu->fd_interrupt);
        enviar_proceso_a_cpu(cpu, proceso);
        
        pthread_mutex_unlock(&mutex_cola_ready);
    }
}

void detener_cronometro_de_proceso_en_exec(t_pcb* proceso){
    if(evaluar_estado_proceso(proceso,EXEC)){
        detener_cronometro_de_proceso(proceso);
    }
}


void reanudar_cronometro_de_proceso_en_exec(t_pcb* proceso){
    if(evaluar_estado_proceso(proceso,EXEC)){
        reanudar_cronometro_de_proceso(proceso);
    }
}

