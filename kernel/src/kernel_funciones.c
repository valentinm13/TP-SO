#include "../headers/kernel_funciones.h"

/******************* PCB *****************************/

t_pcb* crear_proceso(char* archivo, uint32_t tamanio) {
    t_pcb* pcb = malloc(sizeof(t_pcb));
    if (!pcb) {
        log_error(kernel_log, "Error al asignar memoria para el proceso.");
        return NULL;
    }
    pcb->pid = PID_GLOBAL;  // usar el valor actual
    PID_GLOBAL++;           // actualizar la variable global

    pcb->pc = 0;
    pcb->path_archivo = strdup(archivo);
    pcb->estado_actual = NEW;
    pcb->tamanio = tamanio;
    pcb->temporizador_estado_actual = temporal_create();
    pcb->metricas = dictionary_create();
    pcb->rafaga_estimada = ESTIMACION_INICIAL;

    agregar_proceso(pcb);

    return pcb;
}

void agregar_proceso(t_pcb* proceso){
    pthread_mutex_lock(&mutex_pcbs);
    list_add(lista_CPUs,proceso);
    pthread_mutex_unlock(&mutex_pcbs);
}

void actualizar_metricas_estado(t_pcb* pcb, estado_pcb nuevo_estado) { // FALTA CONTROLAR SI ES EXIT EL NUEVO ESTADO PARA NO CREAR EL TEMPORIZADOR
    if (pcb->temporizador_estado_actual != NULL) {
        long ms = temporal_gettime(pcb->temporizador_estado_actual);

        const char* estado_anterior_str = estado_to_string(pcb->estado_actual);

        t_estado_metricas* metricas = dictionary_get(pcb->metricas, (char*)estado_anterior_str);
        if (metricas == NULL) {
            metricas = malloc(sizeof(t_estado_metricas));
            metricas->cantidad_transiciones = 0;
            metricas->tiempo_acumulado_ms = 0;
            dictionary_put(pcb->metricas, strdup(estado_anterior_str), metricas);
        }

        metricas->tiempo_acumulado_ms += ms;

        temporal_destroy(pcb->temporizador_estado_actual);
        pcb->temporizador_estado_actual = NULL;
    }

    // Registrar transición al nuevo estado
    const char* nuevo_estado_str = estado_to_string(nuevo_estado);
    t_estado_metricas* metricas_nuevo = dictionary_get(pcb->metricas, (char*)nuevo_estado_str);

    if (metricas_nuevo == NULL) {
        metricas_nuevo = malloc(sizeof(t_estado_metricas));
        metricas_nuevo->cantidad_transiciones = 0;
        metricas_nuevo->tiempo_acumulado_ms = 0;
        dictionary_put(pcb->metricas, strdup(nuevo_estado_str), metricas_nuevo);
    }

    metricas_nuevo->cantidad_transiciones++;

    // Actualizar estado actual y reiniciar temporizador
    pcb->estado_actual = nuevo_estado;
    pcb->temporizador_estado_actual = temporal_create();
}

void cambiar_de_estado(t_pcb* proceso,estado_pcb estado){
    log_info(kernel_log, "## (<%d>) Pasa del estado <%s> al estado <%s>",proceso->pid,estado_to_string(proceso->estado_actual),estado_to_string(estado));
    actualizar_metricas_estado(proceso,estado);
}


const char* estado_to_string(estado_pcb estado) {
    switch (estado) {
        case NEW: return "NEW";
        case READY: return "READY";
        case EXEC: return "EXEC";
        case BLOCKED: return "BLOCKED";
        case SUSP_READY: return "SUSP_READY";
        case SUSP_BLOCKED: return "SUSP_BLOCKED";
        case EXIT: return "EXIT";
        default: return "DESCONOCIDO";
    }
}
/******************** PLANIFICACION **********************/

void ordenar_cola_PMCP(t_list* lista){
    list_sort(lista,comparar_por_tamanio);
}

bool comparar_por_tamanio(void* a, void* b) {
    t_pcb* pcb_a = (t_pcb*)a;
    t_pcb* pcb_b = (t_pcb*)b;

    return pcb_a->tamanio < pcb_b->tamanio;
}

void algoritmo_PMCP(t_pcb* proceso,t_list* lista){
    ordenar_cola_PMCP(lista);
    if(es_el_proceso_mas_chico(proceso,lista)){
        intentar_transicionar_a_ready(proceso,lista);
    }
}

bool es_el_proceso_mas_chico(t_pcb* pcb, t_list* lista) {
    t_pcb* primero = list_get(lista, 0);
    return (pcb->pid == primero->pid);
}

/******************* CPU *****************************/

t_cpu* crear_cpu(char* id,int fd_dispatch,int fd_interrupt){
    t_cpu* cpu = malloc(sizeof(t_cpu));
    if (!cpu) {
        log_error(kernel_log, "Error al asignar memoria para el cpu.");
        return NULL;
    }
    cpu->id = id;
    cpu->estado = LIBRE;
    cpu->fd_dispatch = fd_dispatch;
    cpu->fd_interrupt = fd_interrupt;
    cpu->proceso_actual = NULL;
    
    return cpu;
}

void agregar_cpu(char* id,int fd_dispatch,int fd_interrupt){
    t_cpu* cpu = crear_cpu(id,fd_dispatch,fd_interrupt);
    pthread_mutex_lock(&mutex_cpus);
    list_add(lista_CPUs,cpu);
    pthread_mutex_unlock(&mutex_cpus);
    sem_post(&sem_cpus_libres);
}


/******************* IO *****************************/

t_io* crear_io(char* nombre,int fd){
    t_io* io = malloc(sizeof(t_io));
    if (!io) {
        log_error(kernel_log, "Error al asignar memoria para el io.");
        return NULL;
    }
    io->nombre = nombre;
    cpu->estado = LIBRE;
    cpu->fd = fd;
    cpu->proceso_actual = NULL;

    agregar_io(io);

    return io;
}

void agregar_io(t_io* io){
    // Obtener la lista de IOs para ese nombre
    pthread_mutex_lock(&mutex_ios);
    t_list* lista_por_nombre = dictionary_get(IOs,io->nombre);
    if (!lista_por_nombre) {
        lista_por_nombre = list_create();
        dictionary_put(IOs,io->nombre, lista_por_nombre);
        log_debug(kernel_log, "Creada nueva lista de IOs para nombre: %s",io->nombre);
    }
    // Agregar la nueva IO a esa lista
    list_add(lista_por_nombre, io);
    log_info(kernel_log, "Registrada IO con nombre '%s' y fd %d",io->nombre,io->fd);
    pthread_mutex_unlock(&mutex_ios);
}

void remover_proceso_blocked_io(t_pcb* proceso) {
    pthread_mutex_lock(&mutex_cola_blocked_io);
    for (int i = 0; i < list_size(cola_blocked_io); i++) {
        bloqueado_io* bloqueado = list_get(cola_blocked_io, i);
        if (bloqueado->proceso == proceso) {
            list_remove_and_destroy_element(cola_blocked_io, i, destruir_bloqueado_io);
            pthread_mutex_unlock(&mutex_cola_blocked_io);
            break;
        }
    }
    pthread_mutex_unlock(&mutex_cola_blocked_io);
}

void destruir_bloqueado_io(void* elem) {
    bloqueado_io* bloqueado = (bloqueado_io*) elem;
    free(bloqueado->nombre_io);  // Libera el string
    free(bloqueado);             // Libera la estructura
}

t_io* encontrar_io_libre(t_list* lista_ios) {
    return list_find(lista_ios, io_esta_libre);
}

bool io_esta_libre(void* elem) {
    t_io* io = (t_io*)elem;
    return io->estado == LIBRE;
}



