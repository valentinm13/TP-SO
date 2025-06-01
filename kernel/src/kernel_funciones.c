#include "../headers/kernel_funciones.h"

/******************* PCB *****************************/

t_pcb *crear_proceso(char* file_name, uint32_t tamanio){
    t_pcb *pcb = malloc(sizeof(t_pcb));
    if (!pcb){
        log_error(kernel_log, "Error al asignar memoria para el proceso.");
        return NULL;
    }
    pthread_mutex_lock(&mutex_PID_GLOBAL);
    pcb->pid = PID_GLOBAL; // usar el valor actual
    PID_GLOBAL++; // actualizar la variable global
    switch (pcb->pid){ //
        case 0:
            pcb->rafaga_estimada = 100;
            break;
        case 1:
            pcb->rafaga_estimada = 100;
            break;
        case 2:
            pcb->rafaga_estimada = 100;
            break;
        case 3:
            pcb->rafaga_estimada = 100; 
            break;
        case 4:
            pcb->rafaga_estimada = 100; 
            break;
        default:
            pcb->rafaga_estimada =  60;
            break;
    }
    pthread_mutex_unlock(&mutex_PID_GLOBAL);        

    pcb->pc = 0;
    pcb->file_name = strdup(file_name);
    pcb->estado_actual = NEW;
    pcb->tamanio = tamanio;
    pcb->temporizador_estado_actual = temporal_create();
    pcb->metricas = inicializar_metricas_estados();
    //pcb->rafaga_estimada = ESTIMACION_INICIAL;
    agregar_proceso(pcb);

    return pcb;
}

void agregar_proceso(t_pcb *proceso){
    pthread_mutex_lock(&mutex_pcbs);
    list_add(lista_PCBs, proceso);
    pthread_mutex_unlock(&mutex_pcbs);
}

void actualizar_metricas_estado(t_pcb *pcb, estado_pcb nuevo_estado){ 
    if (pcb->temporizador_estado_actual != NULL){ 
        long tiempo_ms = temporal_gettime(pcb->temporizador_estado_actual);
        t_estado_metricas *metricas = buscar_metricas_de_estado(pcb->metricas,pcb->estado_actual);
        metricas->tiempo_acumulado_ms += tiempo_ms;
        temporal_destroy(pcb->temporizador_estado_actual);
        pcb->temporizador_estado_actual = NULL;

        if(pcb->estado_actual == EXEC){
            pcb->rafaga_estimada = estimar_siguiente_rafaga(pcb->rafaga_estimada,ALFA,tiempo_ms);
        }

    }
    pcb->estado_actual = nuevo_estado;// Actualizo estado actual 
    t_estado_metricas *metricas_nueva = buscar_metricas_de_estado(pcb->metricas, nuevo_estado);
    metricas_nueva->cantidad_transiciones++; // Se cuenta cuando se entra al estado
    if(nuevo_estado != EXIT) pcb->temporizador_estado_actual = temporal_create(); 
}

t_estado_metricas* buscar_metricas_de_estado(t_dictionary* metricas,estado_pcb estado_proceso){
    const char* estado = estado_to_string(estado_proceso);
    t_estado_metricas* metricas_nueva = dictionary_get(metricas,(char *)estado);
    if (metricas_nueva == NULL){ // Si no existe metrica para ese estado
        metricas_nueva = crear_nueva_metrica(metricas,estado);
    }
    return metricas_nueva;
}

t_estado_metricas* crear_nueva_metrica(t_dictionary* metricas,const char* estado){
        t_estado_metricas* metricas_nueva = malloc(sizeof(t_estado_metricas));
        metricas_nueva->cantidad_transiciones = 0;
        metricas_nueva->tiempo_acumulado_ms = 0;
        dictionary_put(metricas,strdup(estado),metricas_nueva);
        return metricas_nueva;
}

t_dictionary* inicializar_metricas_estados() {
    t_dictionary* metricas = dictionary_create();
    for (int i = 0; i < 7; i++) crear_nueva_metrica(metricas,estado_to_string(i));
    t_estado_metricas* metrica_estado = buscar_metricas_de_estado(metricas,NEW);
    metrica_estado->cantidad_transiciones++;
    return metricas;
}

void log_metricas_proceso(t_pcb* pcb) {
    char* log_line = string_from_format("## (%d) - Métricas de estado:", pcb->pid);
    for (int i = 0; i < 7; i++) {
        const char* estado = estado_to_string(i);
        t_estado_metricas* metricas = dictionary_get(pcb->metricas, (char*)estado);
        uint32_t transiciones = metricas->cantidad_transiciones;
        uint64_t tiempo = metricas->tiempo_acumulado_ms;
        char* linea_estado = string_from_format(" %s (%d) (%lu),", estado, transiciones, tiempo);
        string_append(&log_line, linea_estado);
        free(linea_estado);
    }
    // Eliminar la última coma
    if (string_ends_with(log_line, ",")) {
        log_line[strlen(log_line) - 1] = '\0';
    }
    log_info(kernel_log, "%s", log_line);
    free(log_line);
}


void cambiar_de_estado(t_pcb *proceso, estado_pcb estado){
    log_info(kernel_log, "## (<%d>) Pasa del estado <%s> al estado <%s>", proceso->pid, estado_to_string(proceso->estado_actual), estado_to_string(estado));
    actualizar_metricas_estado(proceso, estado);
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

t_pcb* buscar_proceso_por_PID(uint32_t pid){
    for(int i = 0; i < list_size(lista_PCBs);i++){
        t_pcb* proceso = list_get(lista_PCBs,i);
        if(proceso->pid == pid) return proceso;
    }
    return NULL;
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
        log_trace(kernel_log, "Se encontró el bloqueado_io, %p en la cola. Se elimina", bloqueado_io);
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
        sem_post(&sem_cpus_libres);
    }
}

/******************* IO *****************************/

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