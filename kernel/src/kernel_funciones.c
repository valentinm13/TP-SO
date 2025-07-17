#include "../headers/kernel_funciones.h"

/******************* PCB *****************************/

t_pcb *crear_pcb(char* file_name, uint32_t tamanio) {
    t_pcb *pcb = malloc(sizeof(t_pcb));
    if (!pcb) {
        log_error(kernel_log, "Error al asignar memoria para el proceso.");
        return NULL;
    }

    pthread_mutex_lock(&mutex_PID_GLOBAL);
    pcb->pid = PID_GLOBAL++;
    pthread_mutex_unlock(&mutex_PID_GLOBAL);        

    pcb->pc = 0;
    pcb->file_name = strdup(file_name);
    pcb->estado_actual = NEW;
    pcb->tamanio = tamanio;
    pcb->cronometro_actual = temporal_create();
    pcb->metricas = inicializar_metricas_estados();
    if(string_equals_ignore_case(file_name,"CORTO")){
        pcb->rafaga_estimada = 5.00;
    }
    else{
        pcb->rafaga_estimada = ESTIMACION_INICIAL;
    }
    pthread_mutex_init(&pcb->mutex_estado, NULL);

    // Inicializar timer como inactivo
    pcb->timer_suspension_activo = false;

    return pcb;
}

void eliminar_pcb(t_pcb* pcb) {
    if (!pcb) return;

    // Cancelar timer si está activo
    if (pcb->timer_suspension_activo) {
        timer_delete(pcb->timer_suspension_id);
        pcb->timer_suspension_activo = false;
        log_trace(kernel_log, "Timer eliminado manualmente al destruir el proceso <%d>", pcb->pid);
    }

    if (pcb->file_name) {
        free(pcb->file_name);
    }

    if (pcb->cronometro_actual) {
        temporal_destroy(pcb->cronometro_actual);
    }

    eliminar_metricas_de_proceso(pcb);

    pthread_mutex_destroy(&pcb->mutex_estado);

    free(pcb);
}

/*********************** METRICAS ***********************/

void cambiar_de_estado(t_pcb *proceso, estado_pcb estado, bool fue_desalojado){
    log_info(kernel_log, "## (<%d>) Pasa del estado <%s> al estado <%s>", proceso->pid, estado_to_string(proceso->estado_actual), estado_to_string(estado)); 
    actualizar_metricas_estado(proceso, estado,fue_desalojado);
}

void actualizar_metricas_estado(t_pcb *proceso, estado_pcb nuevo_estado, bool fue_desalojado){
    if (proceso->cronometro_actual != NULL) {
        long tiempo_ms = temporal_gettime(proceso->cronometro_actual);
        t_estado_metricas *metricas = buscar_metricas_de_estado(proceso->metricas, proceso->estado_actual);
        metricas->tiempo_acumulado_ms += tiempo_ms;
        temporal_destroy(proceso->cronometro_actual);
        proceso->cronometro_actual = NULL;

        if (proceso->estado_actual == EXEC) {
            if(fue_desalojado){
                proceso->rafaga_estimada = estimar_siguiente_rafaga_post_desalojo(proceso->rafaga_estimada,tiempo_ms);
            }
            else{
                 proceso->rafaga_estimada = estimar_siguiente_rafaga(proceso->rafaga_estimada, ALFA, tiempo_ms);
            }
        }
    }

    // Cancelar timer si el proceso ya no está en BLOCKED
    if (proceso->timer_suspension_activo) {
        timer_delete(proceso->timer_suspension_id);
        proceso->timer_suspension_activo = false;
        log_trace(kernel_log, "Se cancela timer anterior para el proceso <%d>", proceso->pid);
    }

    proceso->estado_actual = nuevo_estado;

    t_estado_metricas *estado_metricas = buscar_metricas_de_estado(proceso->metricas, nuevo_estado);

    if (nuevo_estado != EXIT && nuevo_estado != BLOCKED) {
        proceso->cronometro_actual = temporal_create();
    }

    if (nuevo_estado == BLOCKED) {
        iniciar_timer_suspension(proceso, TIEMPO_SUSPENSION);
    }

    estado_metricas->cantidad_transiciones++;
}


void iniciar_timer_suspension(t_pcb* proceso, uint64_t tiempo_suspension_ms) {
    // Cancelar un timer anterior si estaba activo
    if (proceso->timer_suspension_activo) {
        timer_delete(proceso->timer_suspension_id);
        proceso->timer_suspension_activo = false;
        log_trace(kernel_log, "Se canceló un timer anterior para el proceso <%d>", proceso->pid);
    }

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
    sev.sigev_value.sival_ptr = timer_suspension;
    sev.sigev_notify_attributes = NULL;

    if (timer_create(CLOCK_REALTIME, &sev, &timer_id) == -1) {
        log_error(kernel_log, "Error al crear el timer para el proceso %d", proceso->pid);
        free(timer_suspension);
        return;
    }

    proceso->timer_suspension_id = timer_id;
    proceso->timer_suspension_activo = true;
    timer_suspension->timer_id = timer_id;

    its.it_value.tv_sec = tiempo_suspension_ms / 1000;
    its.it_value.tv_nsec = (tiempo_suspension_ms % 1000) * 1000000;
    its.it_interval.tv_sec = 0;
    its.it_interval.tv_nsec = 0;

    proceso->cronometro_actual = temporal_create();

    if (timer_settime(timer_id, 0, &its, NULL) == -1) {
        log_error(kernel_log, "Error al iniciar el timer para el proceso %d", proceso->pid);
        temporal_destroy(proceso->cronometro_actual);
        proceso->cronometro_actual = NULL;
        timer_delete(timer_id);
        proceso->timer_suspension_activo = false;
        free(timer_suspension);
        return;
    }

    log_trace(kernel_log, "Se inició timer de suspensión para proceso <%d>", proceso->pid);
}


void handler_timer_suspension(union sigval val) {
    t_timer_suspension* timer_suspension = (t_timer_suspension*) val.sival_ptr;
    t_pcb* proceso = timer_suspension->proceso;

    pthread_mutex_lock(&proceso->mutex_estado);
    log_trace(kernel_log,"Se dispara el timer para intentar pasar a SUSP BLOCKED");
    if (proceso->estado_actual == BLOCKED ) {
        detener_cronometro_de_proceso(proceso);
        proceso->timer_suspension_activo = false;
        if(solicitar_suspension_de_proceso(proceso)){
            cambiar_de_estado(proceso, SUSP_BLOCKED,false);
            intentar_iniciar_procesos();
        }
    }

    proceso->timer_suspension_activo = false;

    pthread_mutex_unlock(&proceso->mutex_estado);

    timer_delete(timer_suspension->timer_id);
    free(timer_suspension);
}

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

bool evaluar_estado_proceso(t_pcb* proceso, estado_pcb estado_actual){
    if(proceso){
        return proceso->estado_actual == estado_actual;
    }
    return false;
}

bool actualizar_pc_de_proceso(t_pcb* proceso, uint32_t pc){
    if(proceso){
        proceso->pc = pc;
        return true;
    }
    return false;
}

void detener_cronometro_de_proceso(t_pcb* proceso){
    if(!proceso) return;
    if(!proceso->cronometro_actual) return;
    temporal_stop(proceso->cronometro_actual);
}

void reanudar_cronometro_de_proceso(t_pcb* proceso){
    if(!proceso) return;
    if(!proceso->cronometro_actual) return;
    temporal_resume(proceso->cronometro_actual);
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

void remover_blocked_io(bloqueado_io* bloqueado_io){
    if(bloqueado_io == NULL) {
        log_trace(kernel_log, "Bloqueado IO es NULL");
        return;
    }
    if (list_remove_element(cola_blocked_io, bloqueado_io)) {
        destruir_bloqueado_io(bloqueado_io);
    } else {
        log_trace(kernel_log, "No se encontró el bloqueado_io, %p en la cola.No se elimina", bloqueado_io);
    }
}

void remover_proceso_blocked_io(t_pcb *proceso){
    if(proceso == NULL) return;
    bloqueado_io* bloqueado_io = encontrar_bloqueado_io(proceso);
    remover_blocked_io(bloqueado_io);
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
    log_trace(kernel_log,"******COLA READY******");
    for(int i=0; i < list_size(cola_ready);i++){
        t_pcb* proceso = list_get(cola_ready,i);
        log_trace(kernel_log,"Proceso<%d> - Orden<%d>",proceso->pid,i);
    }
}

bool comparar_por_rafaga(void* a, void* b) {
    t_pcb* pcb_a = (t_pcb*)a;
    t_pcb* pcb_b = (t_pcb*)b;

    return pcb_a->rafaga_estimada <= pcb_b->rafaga_estimada;
}
double estimar_siguiente_rafaga_post_desalojo(double rafaga_anterior,double rafaga_real_ms){
    double proxima_rafaga = rafaga_anterior - rafaga_real_ms;
    if(proxima_rafaga < 0){
        return 0;
    }
    return proxima_rafaga;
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
    cpu->proceso_pendiente = NULL;
    cpu->proceso_actual = NULL;
    if (pthread_mutex_init(&cpu->mutex_cpu_individual, NULL) != 0) {
        log_error(kernel_log, "Error al inicializar mutex de CPU.");
        free(cpu);
        return NULL;
    }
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

void liberar_cpu(t_cpu* cpu, bool por_desalojo){
    if(cpu){
        pthread_mutex_lock(&cpu->mutex_cpu_individual);
        cpu->estado = LIBRE;
        if(cpu->proceso_pendiente == NULL){
            sem_post(&sem_cpus_libres);
        }
        if(cpu->proceso_pendiente != NULL && por_desalojo){
            agregar_proceso_a_ready_post_desalojo(cpu->proceso_actual);
        } 
        cpu->proceso_actual = NULL;
        pthread_mutex_unlock(&cpu->mutex_cpu_individual);
        sem_post(&cpu->sem_cpu);
    }
}

void ocupar_cpu(t_cpu* cpu, t_pcb* proceso){
    if (cpu){
        sem_wait(&cpu->sem_cpu);
        pthread_mutex_lock(&cpu->mutex_cpu_individual);
        cpu->estado = OCUPADO;
        cpu->proceso_actual = proceso;
        if(cpu->proceso_pendiente == proceso){
            cpu->proceso_pendiente = NULL;
        }
        pthread_mutex_unlock(&cpu->mutex_cpu_individual);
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

void ocupar_io(t_io *io,t_pcb* proceso){
    if(io!= NULL){
        io->estado = OCUPADO;
        io->proceso_actual = proceso;
    }
}
void liberar_io(t_io *io){
    if(io!= NULL){
        io->estado = LIBRE;
        io->proceso_actual = NULL;
    }
}


bool verificar_si_es_la_ultima_io(t_io* io){ // Verifica si es la ultima IO del mismo tipo
    t_list* lista_io = dictionary_get(IOs,io->nombre);
    if(list_size(lista_io) == 1){
        return true;
    }
    return false;
}


void destruir_io(t_io *io){
    if (io != NULL) {
        free(io->nombre);
        free(io);
    }
}


void eliminar_io(t_io* io) {
    if (io == NULL) return;

    // Obtener lista correspondiente al nombre del IO
    t_list *lista_io = dictionary_get(IOs, io->nombre);
    if (lista_io == NULL) return;

    // Remover la IO de la lista (sin liberarla todavía)
    list_remove_element(lista_io, io); 

    // Si era la última IO, eliminar la lista del diccionario
    if (list_is_empty(lista_io)) {
        t_list *lista_removida = dictionary_remove(IOs, io->nombre);
        list_destroy(lista_removida);  // No hace falta destruir elementos, ya se destruyeron arriba
    }

    destruir_io(io);
}

/**************** FUNCIONES PARA MANIPULAR COLAS**************/

void agregar_proceso_a_new(t_pcb* proceso){
    pthread_mutex_lock(&mutex_cola_susp_ready);
    pthread_mutex_lock(&mutex_cola_new);
    log_info(kernel_log, "## (%d) Se crea el proceso - %s - Estado: NEW", proceso->pid,proceso->file_name);
    list_add(cola_new, proceso);
    log_debug(kernel_log, "## (<%d>) Se agrega el proceso a lista NEW", proceso->pid);
    manejar_planificacion_new(proceso);
    pthread_mutex_unlock(&mutex_cola_new);
    pthread_mutex_unlock(&mutex_cola_susp_ready);
}

void manejar_planificacion_new(t_pcb* proceso) {
    bool susp_ready_vacia = list_is_empty(cola_susp_ready);
    if (susp_ready_vacia) {
        aplicar_planificacion_cola_new_o_susp_ready(cola_new, proceso);
    } else if (string_equals_ignore_case(ALGORITMO_INGRESO_A_READY, "PMCP")) {
        ordenar_cola_PMCP(cola_new);
    }
}

void aplicar_planificacion_cola_new_o_susp_ready(t_list* lista, t_pcb* proceso){
    if (string_equals_ignore_case(ALGORITMO_INGRESO_A_READY, "PMCP")) {
        ordenar_cola_PMCP(lista);
        if (es_el_proceso_mas_chico(proceso, lista)) {
            intentar_cargar_en_memoria_y_ready(lista, proceso);
        }
    }
    
    if (string_equals_ignore_case(ALGORITMO_INGRESO_A_READY, "FIFO") && list_size(lista) == 1) {
        intentar_cargar_en_memoria_y_ready(lista, proceso);
    }
    
    if(!string_equals_ignore_case(ALGORITMO_INGRESO_A_READY, "FIFO") && 
       !string_equals_ignore_case(ALGORITMO_INGRESO_A_READY, "PMCP")){
        log_error(kernel_log, "No se reconoce el ALGORITMO_INGRESO_A_READY %s", ALGORITMO_INGRESO_A_READY);
    }
}

bool intentar_cargar_en_memoria_y_ready(t_list* lista, t_pcb* proceso) {
    bool exito = false;
    if (lista == cola_susp_ready) {
        exito = solicitar_des_suspension_de_proceso(proceso);
    } else {
        exito = solicitar_memoria_para_proceso(proceso);
    }
    if (exito) {
        list_remove(lista, 0);  // se asume que el proceso está al principio
        agregar_proceso_a_ready(proceso);
        return true;
    }
    return false;
}

void agregar_proceso_a_ready(t_pcb* proceso){
    pthread_mutex_lock(&mutex_cola_ready);
    cambiar_de_estado(proceso,READY,false);
    list_add(cola_ready,proceso);
    aplicar_planificacion_cola_ready(proceso);
    pthread_mutex_unlock(&mutex_cola_ready);
}

void agregar_proceso_a_ready_post_desalojo(t_pcb* proceso){
    pthread_mutex_lock(&proceso->mutex_estado);
    cambiar_de_estado(proceso,READY,true);
    pthread_mutex_unlock(&proceso->mutex_estado);
    list_add(cola_ready,proceso);
    aplicar_planificacion_cola_ready(proceso);
}

void aplicar_planificacion_cola_ready(t_pcb* proceso){
    if(string_equals_ignore_case(ALGORITMO_CORTO_PLAZO, "FIFO") || string_equals_ignore_case(ALGORITMO_CORTO_PLAZO, "SJF")){
        sem_post(&sem_procesos_ready);
        return;
    }
    if(string_equals_ignore_case(ALGORITMO_CORTO_PLAZO, "SRT")){
        pthread_mutex_lock(&mutex_procesos_srt);
        queue_push(procesos_srt,proceso);
        pthread_mutex_unlock(&mutex_procesos_srt);
        sem_post(&sem_planificador_srt);
        return; 
    }
}

void agregar_proceso_a_susp_ready(t_pcb* proceso){
    pthread_mutex_lock(&mutex_cola_susp_ready);
    cambiar_de_estado(proceso,SUSP_READY,false); // Ya esta puesto el mutex
    list_add(cola_susp_ready, proceso);
    aplicar_planificacion_cola_new_o_susp_ready(cola_susp_ready,proceso);
    pthread_mutex_unlock(&mutex_cola_susp_ready);
}

void agregar_proceso_a_blocked_io(t_pcb* proceso,char* nombre_io, uint32_t tiempo){
    pthread_mutex_lock(&mutex_cola_blocked_io);
    pthread_mutex_lock(&proceso->mutex_estado);
    cambiar_de_estado(proceso,BLOCKED,false);
    pthread_mutex_unlock(&proceso->mutex_estado);
    bloqueado_io* bloqueado_io = crear_bloqueado_io(proceso,nombre_io,tiempo);
    list_add(cola_blocked_io,bloqueado_io);
    pthread_mutex_unlock(&mutex_cola_blocked_io);
}

void cambiar_proceso_a_ready_correspondiente(t_pcb* proceso){
    pthread_mutex_lock(&proceso->mutex_estado);
    if(proceso->estado_actual == SUSP_BLOCKED) agregar_proceso_a_susp_ready(proceso);
    else agregar_proceso_a_ready(proceso);
    pthread_mutex_unlock(&proceso->mutex_estado);  
}

bool hay_proceso_disponible(t_pcb** proceso, t_list** lista_origen) {
    if (!list_is_empty(cola_susp_ready)) {
        *proceso = list_get(cola_susp_ready, 0);
        *lista_origen = cola_susp_ready;
        return true;
    } else if (!list_is_empty(cola_new)) {
        *proceso = list_get(cola_new, 0);
        *lista_origen = cola_new;
        return true;
    }
    return false;
}

void intentar_iniciar_procesos() {
    while (true) {
        t_pcb* proceso = NULL;
        t_list* lista_origen = NULL;

        // Tomar ambos mutex (siempre en el mismo orden para evitar deadlocks)
        pthread_mutex_lock(&mutex_cola_susp_ready);
        pthread_mutex_lock(&mutex_cola_new);

        if (!hay_proceso_disponible(&proceso, &lista_origen)) {
            pthread_mutex_unlock(&mutex_cola_new);
            pthread_mutex_unlock(&mutex_cola_susp_ready);
            log_trace(kernel_log, "NEW y SUSP_READY vacías, no hay procesos para iniciar.");
            break;
        }

        // Intentar cargar en memoria y pasar a READY
        bool exito = intentar_cargar_en_memoria_y_ready(lista_origen,proceso);

        // Liberar los mutex (siempre)
        pthread_mutex_unlock(&mutex_cola_new);
        pthread_mutex_unlock(&mutex_cola_susp_ready);

        if (!exito) {
            log_warning(kernel_log, "No se pudo cargar el proceso %d en memoria. Se detiene el intento de iniciar procesos.", proceso->pid);
            break;
        }
    }
}

/**************** FUNCIONES AUXILIARES **************/

void esperar_enter(){
    int c;
    printf("Presione Enter para planificar...\n");
    c = getchar();
    while (c != '\n')
    {
        // Limpiar caracteres hasta el próximo '\n'
        while ((c = getchar()) != '\n' && c != EOF);
        printf("Por favor, presione Enter para planificar...\n");
        c = getchar();
    }
}