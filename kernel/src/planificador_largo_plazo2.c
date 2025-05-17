#include "../headers/planificador_largo_plazo2.h"

pthread_mutex_t mutex_memoria = PTHREAD_MUTEX_INITIALIZER;
uint32_t memoria_disponible = 1124; 

void probar_planificar_lp(){ // Para probar las funciones del planificador
    t_pcb* p1 = syscall_INIT_PROC("archivo1",500);
    t_pcb* p2 = syscall_INIT_PROC("archivo2",1000);
    // probar_susp_ready("archivoSUSP1",250);
    syscall_EXIT(p1);
    t_pcb* p3 = syscall_INIT_PROC("archivo3",300);
    t_pcb* p4 = syscall_INIT_PROC("archivo3",100);
    syscall_EXIT(p4);
    syscall_EXIT(p2);
    syscall_EXIT(p3);
    // probar_susp_ready("archivoSUSP2",1550);
    // syscall_INIT_PROC("archvivo4",900);
    // syscall_INIT_PROC("archvivo5",100);
    // // probar_susp_ready("archivoSUSP3",50);
    // // probar_susp_ready("archivoSUSP4",1050);
    // // t_pcb* proceso = crear_proceso("eliminado",1000);
    // syscall_INIT_PROC("archvivo5",20);
    // syscall_INIT_PROC("archvivo5",30);
    // t_pcb* proceso2 = crear_proceso("eliminado",4000);
    
}

/***************** INIT PROC **************************/

t_pcb* syscall_INIT_PROC(char* archivo, uint32_t tamanio){
    t_pcb* proceso = crear_proceso(archivo,tamanio);
    agregar_proceso_a_new(proceso);
    return proceso;
}

void agregar_proceso_a_new(t_pcb* proceso){
    pthread_mutex_lock(&mutex_cola_new);
        log_info(kernel_log, "## (<%d>) Se crea el proceso - Estado: NEW", proceso->pid);
        log_debug(kernel_log,"Proceso <%d> - archivo: %s", proceso->pid, proceso->path_archivo);
        
        bool estaba_vacia = list_is_empty(cola_new);
        list_add(cola_new, proceso);

        pthread_mutex_lock(&mutex_cola_susp_ready);
            if(list_is_empty(cola_susp_ready)){
                if (strcmp(ALGORITMO_COLA_NEW, "PMCP") == 0) {
                    algoritmo_PMCP(proceso,cola_new);
                } 
                else if (strcmp(ALGORITMO_COLA_NEW, "FIFO") == 0 && estaba_vacia){
                    intentar_transicionar_a_ready(proceso,cola_new);        
                }
            }
            else{
                if (strcmp(ALGORITMO_COLA_NEW, "PMCP") == 0) {
                    ordenar_cola_PMCP(cola_new);
                } 
            }
        pthread_mutex_unlock(&mutex_cola_susp_ready);
        
    pthread_mutex_unlock(&mutex_cola_new);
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
bool intentar_transicionar_a_ready(t_pcb* proceso, t_list* lista) {
    // if (solicitar_memoria_para_proceso(proceso)) {
    pthread_mutex_lock(&mutex_conexion_kernel_memoria);
        if (enviar_proceso_a_memoria(proceso)) {
            list_remove(lista, 0); // remover de la lista correcta
            agregar_proceso_a_ready(proceso); // pasar a READY
            pthread_mutex_unlock(&mutex_conexion_kernel_memoria);
            return true;
        }
    pthread_mutex_unlock(&mutex_conexion_kernel_memoria);
    return false;
}

void agregar_proceso_a_ready(t_pcb* proceso){
    pthread_mutex_lock(&mutex_cola_ready);
    cambiar_de_estado(proceso,READY);
    list_add(cola_ready,proceso);
    pthread_mutex_unlock(&mutex_cola_ready);
}

void ordenar_cola_PMCP(t_list* lista){
    list_sort(lista,comparar_por_tamanio);
}

bool comparar_por_tamanio(void* a, void* b) {
    t_pcb* pcb_a = (t_pcb*)a;
    t_pcb* pcb_b = (t_pcb*)b;

    return pcb_a->tamanio < pcb_b->tamanio;
}

/********************** PRUEBA PARA SUSP. READY *********************/
void probar_susp_ready(char* archivo,uint32_t tamanio){
    t_pcb* proceso = crear_proceso(archivo,tamanio);
    proceso->estado_actual = SUSP_READY;
    log_info(kernel_log, "## (<%d>) Se crea el proceso - Estado: SUSP_READY ", proceso->pid);
    log_debug(kernel_log,"Proceso <%d> - archivo: %s", proceso->pid, proceso->path_archivo);
    agregar_proceso_a_susp_ready(proceso);
}

void agregar_proceso_a_susp_ready(t_pcb* proceso){
    pthread_mutex_lock(&mutex_cola_susp_ready);
    bool estaba_vacia = list_is_empty(cola_susp_ready);
    list_add(cola_susp_ready, proceso);
    if (strcmp(ALGORITMO_COLA_NEW, "PMCP") == 0) {
            algoritmo_PMCP(proceso,cola_susp_ready);
    } 
    else if (strcmp(ALGORITMO_COLA_NEW, "FIFO") == 0 && estaba_vacia){
            intentar_transicionar_a_ready(proceso,cola_susp_ready);
    }
    pthread_mutex_unlock(&mutex_cola_susp_ready);
}

/******************** EXIT **************************/

void syscall_EXIT(t_pcb* proceso){
    // solicitar_liberacion_memoria(proceso);
    solicitar_eliminar_memoria(proceso);
    cambiar_de_estado(proceso,EXIT);
    // free(proceso);
    intentar_iniciar_procesos();
}

void intentar_iniciar_procesos(){
    while (1) {
        t_pcb* proceso = NULL; 
        t_list* lista = NULL;

        // 1. Intentar obtener de SUSP_READY
        log_trace(kernel_log,"Probando con SUSP_READY");
        pthread_mutex_lock(&mutex_cola_susp_ready);

        if (!list_is_empty(cola_susp_ready)) {
            proceso = list_get(cola_susp_ready, 0);
            lista = cola_susp_ready;
        } else {
            // 2. Si SUSP_READY vacía, intentar obtener de NEW
            log_trace(kernel_log,"Probando con NEW");
            pthread_mutex_lock(&mutex_cola_new);
            if (!list_is_empty(cola_new)) {
                proceso = list_get(cola_new, 0);
                lista = cola_new;
            } else {
                pthread_mutex_unlock(&mutex_cola_new);
                pthread_mutex_unlock(&mutex_cola_susp_ready);
                break; // ambas listas vacías → salir
            }
        }
        // 3. Intentar cargar en Memoria
        if (intentar_transicionar_a_ready(proceso,lista)) {
            if (lista == cola_new ) pthread_mutex_unlock(&mutex_cola_new);
            pthread_mutex_unlock(&mutex_cola_susp_ready);
        }else{
            if (lista == cola_new ) pthread_mutex_unlock(&mutex_cola_new);
            pthread_mutex_unlock(&mutex_cola_susp_ready);
            break; // no seguir intentando si Memoria no acepta
        }
    }
}

void solicitar_liberacion_memoria(t_pcb* proceso){
    pthread_mutex_lock(&mutex_memoria);
    memoria_disponible += proceso->tamanio;
    log_trace(kernel_log,"Eliminacion de proceso, la memoria dispoible es %d:",memoria_disponible);
    pthread_mutex_unlock(&mutex_memoria);
}

/********************* FUNCIONES AUXILIARES ***************************/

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

    return pcb;
}

// bool solicitar_memoria_para_proceso(t_pcb* proceso){
//     pthread_mutex_lock(&mutex_memoria);
    
//     if (proceso->tamanio <= memoria_disponible) {
//         memoria_disponible -= proceso->tamanio;
//         pthread_mutex_unlock(&mutex_memoria);
//         log_debug(kernel_log, "Memoria asignada a PID %d. Memoria restante: %u", proceso->pid, memoria_disponible);
//         return true;
//     } else {
//         pthread_mutex_unlock(&mutex_memoria);
//         log_debug(kernel_log, "No hay memoria suficiente para PID %d. Requiere %u, disponible %u", proceso->pid, proceso->tamanio, memoria_disponible);
//         return false;
//     }
// }