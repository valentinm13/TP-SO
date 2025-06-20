#include "../headers/kernel_funciones.h"

/******************* PCB *****************************/

t_pcb *crear_pcb(char* file_name, uint32_t tamanio){
    t_pcb *pcb = malloc(sizeof(t_pcb));
    if (!pcb){
        log_error(kernel_log, "Error al asignar memoria para el proceso.");
        return NULL;
    }
    pthread_mutex_lock(&mutex_PID_GLOBAL);
    pcb->pid = PID_GLOBAL;
    PID_GLOBAL++;
    pthread_mutex_unlock(&mutex_PID_GLOBAL);        

    pcb->pc = 0;
    pcb->file_name = strdup(file_name);
    pcb->estado_actual = NEW;
    pcb->tamanio = tamanio;
    pcb->cronometro_actual = temporal_create();
    //clock_gettime(CLOCK_MONOTONIC, &pcb->marca_tiempo_estado);
    pcb->metricas = inicializar_metricas_estados();
    pcb->rafaga_estimada = ESTIMACION_INICIAL;
    pthread_mutex_init(&pcb->mutex_estado, NULL);
    return pcb;
}

void eliminar_pcb(t_pcb* pcb) {
    if (pcb) {
        // Liberar el nombre de archivo si existe
        if (pcb->file_name) {
            free(pcb->file_name);
        }

        // Detener y liberar el cronómetro si está activo
        if (pcb->cronometro_actual) {
            temporal_destroy(pcb->cronometro_actual);
        }

        // Liberar el diccionario de métricas
        eliminar_metricas_de_proceso(pcb);

        // Destruir el mutex (no libera memoria, pero es buena práctica)
        pthread_mutex_destroy(&pcb->mutex_estado);

        // Finalmente liberar el PCB
        free(pcb);
    }
}

/*********************** METRICAS ***********************/

void cambiar_de_estado(t_pcb *proceso, estado_pcb estado){
    log_info(kernel_log, "## (<%d>) Pasa del estado <%s> al estado <%s>", proceso->pid, estado_to_string(proceso->estado_actual), estado_to_string(estado)); 
    actualizar_metricas_estado(proceso, estado);
}

void actualizar_metricas_estado(t_pcb *proceso, estado_pcb nuevo_estado){
    if (proceso->cronometro_actual != NULL){ 
        long tiempo_ms = temporal_gettime(proceso->cronometro_actual);
        t_estado_metricas *metricas = buscar_metricas_de_estado(proceso->metricas,proceso->estado_actual);
        metricas->tiempo_acumulado_ms += tiempo_ms;
        temporal_destroy(proceso->cronometro_actual);
        proceso->cronometro_actual = NULL;

        if(proceso->estado_actual == EXEC){
            proceso->rafaga_estimada = estimar_siguiente_rafaga(proceso->rafaga_estimada,ALFA,tiempo_ms);
        }

    }
    proceso->estado_actual = nuevo_estado;// Actualizo estado actual 
    t_estado_metricas *estado_metricas = buscar_metricas_de_estado(proceso->metricas, nuevo_estado);
    if(nuevo_estado != EXIT && nuevo_estado != BLOCKED) proceso->cronometro_actual = temporal_create(); 
    if(nuevo_estado == BLOCKED) iniciar_timer_suspension(proceso, TIEMPO_SUSPENSION);
    estado_metricas->cantidad_transiciones++; // Se cuenta cuando se entra al estado
}

void iniciar_timer_suspension(t_pcb* proceso, uint64_t tiempo_suspension_ms) {
    struct sigevent sev;
    struct itimerspec its;
    timer_t timer_id;

    t_timer_suspension* timer_suspension = malloc(sizeof(t_timer_suspension));
    if (!timer_suspension) {
        log_error(kernel_log, "No hay memoria para timer_suspension");
        return;
    }
    timer_suspension->proceso = proceso;

    sev.sigev_notify = SIGEV_THREAD;
    sev.sigev_notify_function = handler_timer_suspension;
    sev.sigev_value.sival_ptr = timer_suspension; // paso la estructura completa
    sev.sigev_notify_attributes = NULL;

    if (timer_create(CLOCK_REALTIME, &sev, &timer_id) == -1) {
        log_error(kernel_log, "Error al crear el timer para el proceso %d", proceso->pid);
        free(timer_suspension);
        return;
    }
    timer_suspension->timer_id = timer_id;

    its.it_value.tv_sec = tiempo_suspension_ms / 1000;
    its.it_value.tv_nsec = (tiempo_suspension_ms % 1000) * 1000000;
    its.it_interval.tv_sec = 0;      // No es periódico
    its.it_interval.tv_nsec = 0;

   proceso->cronometro_actual = temporal_create();

    if (timer_settime(timer_id, 0, &its, NULL) == -1) {
        log_error(kernel_log, "Error al iniciar el timer para el proceso %d", proceso->pid);
        temporal_destroy(proceso->cronometro_actual);
        proceso->cronometro_actual = NULL;
        timer_delete(timer_id);
        free(timer_suspension);
        return;}

}

void handler_timer_suspension(union sigval val) {
    t_timer_suspension* timer_suspension = (t_timer_suspension*) val.sival_ptr;
    pthread_mutex_lock(&timer_suspension->proceso->mutex_estado);
    temporal_stop(timer_suspension->proceso->cronometro_actual);
    timer_delete(timer_suspension->timer_id); // elimino timer para liberar recursos

    if (timer_suspension->proceso->estado_actual == BLOCKED) {
        if(solicitar_suspension_de_proceso(timer_suspension->proceso)){
            cambiar_de_estado(timer_suspension->proceso,SUSP_BLOCKED);
        }
    }
    pthread_mutex_unlock(&timer_suspension->proceso->mutex_estado);

    free(timer_suspension); // libero memoria de la estructura auxiliar
}

// void actualizar_metricas_estado(t_pcb *proceso, estado_pcb nuevo_estado) {
//     log_info(kernel_log, "## (<%d>) Pasa del estado <%s> al estado <%s>", 
//              proceso->pid, estado_to_string(proceso->estado_actual), estado_to_string(nuevo_estado));

//     struct timespec ahora;
//     clock_gettime(CLOCK_MONOTONIC, &ahora);

//     if (proceso->estado_actual != EXIT) {
//         long tiempo_ms = (ahora.tv_sec - proceso->marca_tiempo_estado.tv_sec) * 1000
//                        + (ahora.tv_nsec - proceso->marca_tiempo_estado.tv_nsec) / 1000000;

//         t_estado_metricas *metricas = buscar_metricas_de_estado(proceso->metricas, proceso->estado_actual);
//         metricas->tiempo_acumulado_ms += tiempo_ms;

//         if (proceso->estado_actual == EXEC) {
//             proceso->rafaga_estimada = estimar_siguiente_rafaga(proceso->rafaga_estimada, ALFA, tiempo_ms);
//         }
//     }

//     proceso->estado_actual = nuevo_estado;

//     // Registrar transición
//     t_estado_metricas *estado_metricas = buscar_metricas_de_estado(proceso->metricas, nuevo_estado);
//     estado_metricas->cantidad_transiciones++;

//     // Guardar nueva marca de tiempo si no es EXIT
//     if (nuevo_estado != EXIT)
//         clock_gettime(CLOCK_MONOTONIC, &proceso->marca_tiempo_estado);

//     if (nuevo_estado == BLOCKED)
//         iniciar_timer_suspension(proceso, TIEMPO_SUSPENSION);

//     if (nuevo_estado == READY)
//         log_metricas_proceso(proceso);
// }

// void iniciar_timer_suspension(t_pcb* proceso, uint64_t tiempo_suspension_ms) {
//     t_timer_suspension* timer_suspension = malloc(sizeof(t_timer_suspension));
//     timer_suspension->proceso = proceso;

//     struct sigevent sev;
//     struct itimerspec its;

//     sev.sigev_notify = SIGEV_THREAD;
//     sev.sigev_notify_function = handler_timer_suspension;
//     sev.sigev_value.sival_ptr = timer_suspension;
//     sev.sigev_notify_attributes = NULL;

//     if (timer_create(CLOCK_REALTIME, &sev, &timer_suspension->timer_id) == -1) {
//         log_error(kernel_log, "Error al crear el timer para el proceso %d", proceso->pid);
//         free(timer_suspension);
//         return;
//     }

//     its.it_value.tv_sec = tiempo_suspension_ms / 1000;
//     its.it_value.tv_nsec = (tiempo_suspension_ms % 1000) * 1000000;
//     its.it_interval.tv_sec = 0;
//     its.it_interval.tv_nsec = 0;

//     if (timer_settime(timer_suspension->timer_id, 0, &its, NULL) == -1) {
//         log_error(kernel_log, "Error al iniciar el timer para el proceso %d", proceso->pid);
//         timer_delete(timer_suspension->timer_id);
//         free(timer_suspension);
//     }
// }

// void handler_timer_suspension(union sigval val) {
//     t_timer_suspension* timer_suspension = (t_timer_suspension*) val.sival_ptr;
//     t_pcb* proceso = timer_suspension->proceso;

//     pthread_mutex_lock(&proceso->mutex_estado);
//     if (proceso->estado_actual == BLOCKED) {
//         actualizar_metricas_estado(proceso, SUSP_BLOCKED);
//     }
//     pthread_mutex_unlock(&proceso->mutex_estado);

//     timer_delete(timer_suspension->timer_id);
//     free(timer_suspension);
// }

t_estado_metricas* crear_nuevo_estado_metricas(){
        t_estado_metricas* estado_metricas = malloc(sizeof(t_estado_metricas));
        estado_metricas->cantidad_transiciones = 0;
        estado_metricas->tiempo_acumulado_ms = 0;
        return estado_metricas;
}


void eliminar_estado_metricas(t_estado_metricas* estado_metricas) {
    if (estado_metricas) {
        free(estado_metricas);
    }
}

void eliminar_metricas_de_proceso(t_pcb* pcb) {
    if (pcb && pcb->metricas) {
        dictionary_destroy_and_destroy_elements(pcb->metricas, (void*) eliminar_estado_metricas);
        pcb->metricas = NULL;
    }
}

t_estado_metricas* buscar_metricas_de_estado(t_dictionary* metricas,estado_pcb estado_proceso){
    const char* estado = estado_to_string(estado_proceso);
    t_estado_metricas* estado_metricas = dictionary_get(metricas,(char *)estado);
    if (estado_metricas == NULL){ // Si no existe metrica para ese estado
        estado_metricas = crear_nuevo_estado_metricas(estado);
        dictionary_put(metricas,(char *)estado,estado_metricas);
    }
    return estado_metricas;
}

t_dictionary* inicializar_metricas_estados() {
    t_dictionary* metricas = dictionary_create();
    t_estado_metricas* metrica_estado = buscar_metricas_de_estado(metricas,NEW);
    metrica_estado->cantidad_transiciones++;
    return metricas;
}

void log_metricas_proceso(t_pcb* pcb) {
    char* log_line = string_from_format("## (%d) - Métricas de estado:", pcb->pid);

    for (int i = 0; i < 7; i++) {
        const char* estado = estado_to_string(i);
        t_estado_metricas* metricas = dictionary_get(pcb->metricas, (char*)estado);

        if (metricas != NULL) {
            uint32_t transiciones = metricas->cantidad_transiciones;
            uint64_t tiempo = metricas->tiempo_acumulado_ms;
            char* linea_estado = string_from_format(" %s (%d) (%lu),", estado, transiciones, tiempo);
            string_append(&log_line, linea_estado);
            free(linea_estado);
        }
    }

    // Eliminar la última coma si existe
    if (string_ends_with(log_line, ",")) {
        log_line[strlen(log_line) - 1] = '\0';
    }

    log_info(kernel_log, "%s", log_line);
    free(log_line);
}


const char *estado_to_string(estado_pcb estado){
    switch (estado)
    {
    case NEW:
        return "NEW";
    case READY:
        return "READY";
    case EXEC:
        return "EXEC";
    case BLOCKED:
        return "BLOCKED";
    case SUSP_READY:
        return "SUSP.READY";
    case SUSP_BLOCKED:
        return "SUSP.BLOCKED";
    case EXIT:
        return "EXIT";
    default:
        return "DESCONOCIDO";
    }
}

bool actualizar_pc_de_proceso(t_pcb* proceso, uint32_t pc){
    if(proceso){
        proceso->pc = pc;
        return true;
    }
    return false;
}
/**********************BLOQUEADO IO************************/

bloqueado_io *crear_bloqueado_io(t_pcb *proceso, char *nombre_io, uint32_t tiempo)
{
    bloqueado_io *bloqueado_io = malloc(sizeof(bloqueado_io));
    bloqueado_io->nombre_io = string_duplicate(nombre_io);
    bloqueado_io->estado = LIBRE;
    bloqueado_io->proceso = proceso;
    bloqueado_io->tiempo = tiempo;
    return bloqueado_io;
}

void remover_proceso_blocked_io(t_pcb *proceso)
{
    pthread_mutex_lock(&mutex_cola_blocked_io);
    bloqueado_io* bloqueado_io = encontrar_bloqueado_io(proceso);
    if (list_remove_element(cola_blocked_io, bloqueado_io)) {
        destruir_bloqueado_io(bloqueado_io);
    } else {
        log_trace(kernel_log, "NO se encontró el bloqueado_io, %p en la cola.NO se elimina", bloqueado_io);
    }
    pthread_mutex_unlock(&mutex_cola_blocked_io);
}

bloqueado_io* encontrar_bloqueado_io(t_pcb* proceso) {
    if (proceso != NULL){
        for (int i = 0; i < list_size(cola_blocked_io); i++) {
            bloqueado_io* bloqueado = list_get(cola_blocked_io, i);
            if (bloqueado->proceso == proceso) {
                return bloqueado;
            }
        }
    }
    return NULL;
}

void destruir_bloqueado_io(bloqueado_io* bloqueado) {
    free(bloqueado->nombre_io);  // Libera el string
    free(bloqueado);             // Libera la estructura
}
/******************** PLANIFICACION **********************/

void ordenar_cola_PMCP(t_list *lista){
    list_sort(lista, comparar_por_tamanio);
}

bool comparar_por_tamanio(void *a, void *b){
    t_pcb *pcb_a = (t_pcb *)a;
    t_pcb *pcb_b = (t_pcb *)b;

    return pcb_a->tamanio <= pcb_b->tamanio;
}

bool es_el_proceso_mas_chico(t_pcb *pcb, t_list *lista){
    t_pcb *primero = list_get(lista, 0);
    return (pcb->pid == primero->pid);
}

void ordenar_cola_por_rafaga(t_list* lista){
    list_sort(cola_ready, comparar_por_rafaga);
    log_info(kernel_log,"*********LISTA READY*********");
    for(int i=0; i < list_size(cola_ready);i++){
        t_pcb* proceso = list_get(cola_ready,i);
        log_info(kernel_log,"Proceso<%d> - Orden<%d>",proceso->pid,i);
    }
}

bool comparar_por_rafaga(void* a, void* b) {
    t_pcb* pcb_a = (t_pcb*)a;
    t_pcb* pcb_b = (t_pcb*)b;

    return pcb_a->rafaga_estimada <= pcb_b->rafaga_estimada;
}


double estimar_siguiente_rafaga(double rafaga_anterior, double alfa, double rafaga_real_ms){
    return alfa * rafaga_real_ms + (1 - alfa) * rafaga_anterior;
}

/******************* CPU *****************************/

t_cpu *crear_cpu(char *id, int fd_dispatch, int fd_interrupt){
    t_cpu *cpu = malloc(sizeof(t_cpu));
    if (!cpu)
    {
        log_error(kernel_log, "Error al asignar memoria para el cpu.");
        return NULL;
    }
    cpu->id = id;
    cpu->estado = LIBRE;
    cpu->fd_dispatch = fd_dispatch;
    cpu->fd_interrupt = fd_interrupt;
    cpu->proceso_actual = NULL;
    // Inicializamos el semáforo individual en 1 (disponible)
    sem_init(&cpu->sem_cpu, 0, 1);

    return cpu;
}

t_cpu *registar_cpu(char *id_cpu, int fd, bool es_dispatch){
    pthread_mutex_lock(&mutex_cpus);

    t_cpu *cpu = dictionary_get(CPUs, id_cpu);

    if (cpu == NULL)
    { // Si no se registro ninguna con ese id
        if (es_dispatch)
        {
            cpu = crear_cpu(id_cpu, fd, -1);
            log_debug(kernel_log, "CPU [%s] se conectó por DISPATCH (fd=%d)", id_cpu, fd);
        }
        else
        {
            cpu = crear_cpu(id_cpu, -1, fd);
            log_debug(kernel_log, "CPU [%s] se conectó por INTERRUPT (fd=%d)", id_cpu, fd);
        }
        dictionary_put(CPUs, cpu->id, cpu);
    }
    else
    { // Si habia una registrada
        if (es_dispatch)
        {
            cpu->fd_dispatch = fd;
            log_debug(kernel_log, "CPU [%s] se registro por DISPATCH (fd=%d)", id_cpu, fd);
        }
        else
        {
            cpu->fd_interrupt = fd;
            log_debug(kernel_log, "CPU [%s] se registro por INTERRUPT (fd=%d)", id_cpu, fd);
        }
    }
    if (cpu->fd_dispatch != -1 && cpu->fd_interrupt != -1)
    {
        log_debug(kernel_log, "CPU[%s] libre", cpu->id);
        sem_post(&sem_cpus_libres);
    }
    pthread_mutex_unlock(&mutex_cpus);

    return cpu;
}

void liberar_cpu(t_cpu* cpu){
    if(cpu){
        cpu->estado = LIBRE;
        cpu->proceso_actual = NULL;
        sem_post(&cpu->sem_cpu);      
        sem_post(&sem_cpus_libres);
    }
}

/******************* IO *****************************/

t_syscall_io_args* crear_t_syscall_io_args(t_pcb* proceso,char* nombre_io, uint32_t tiempo){
    t_syscall_io_args* args = malloc(sizeof(t_syscall_io_args));
    args->proceso = proceso;
    args->nombre_io = strdup(nombre_io); 
    args->tiempo = tiempo;
    return args;
}

void eliminar_t_syscall_io_args(t_syscall_io_args* args){
    if(args){
        free(args->nombre_io); 
        free(args);
    }
}

t_io *crear_io(char *nombre, int fd){
    t_io *io = malloc(sizeof(t_io));
    if (!io)
    {
        log_error(kernel_log, "Error al asignar memoria para el io.");
        return NULL;
    }
    io->nombre = nombre;
    io->estado = LIBRE;
    io->fd = fd;
    io->proceso_actual = NULL;

    return io;
}

t_io *registrar_io(char *nombre, int fd){
    t_io *io = crear_io(nombre, fd);
    // Obtener la lista de IOs para ese nombre
    pthread_mutex_lock(&mutex_ios);
    t_list *lista_por_nombre = dictionary_get(IOs, io->nombre);
    if (!lista_por_nombre)
    {
        lista_por_nombre = list_create();
        dictionary_put(IOs, io->nombre, lista_por_nombre);
        log_debug(kernel_log, "Creada nueva lista de IOs para nombre: %s", io->nombre);
    }
    // Agregar la nueva IO a esa lista
    list_add(lista_por_nombre, io);
    log_info(kernel_log, "Registrada IO con nombre '%s' y fd %d", io->nombre, io->fd);
    pthread_mutex_unlock(&mutex_ios);
    return io;
}

t_io *encontrar_io_libre(t_list *lista_ios){
    return list_find(lista_ios, io_esta_libre);
}

bool io_esta_libre(void *elem){
    t_io *io = (t_io *)elem;
    return io->estado == LIBRE;
}

void remover_io(t_io *io){
    t_list *lista_io = dictionary_get(IOs, io->nombre);
    list_remove_element(lista_io, io);
    eliminar_io(io);
}

void eliminar_io(t_io *io){
    if (io != NULL)
    {
        free(io->nombre);
        free(io);
    }
}

/**************** FUNCIONES AUXILIARES **************/

void esperar_enter(){
    int c;
    printf("Presioná Enter para continuar...\n");
    c = getchar();
    while (c != '\n')
    {
        // Limpiar caracteres hasta el próximo '\n'
        while ((c = getchar()) != '\n' && c != EOF);
        printf("Por favor, presioná Enter para continuar...\n");
        c = getchar();
    }
}