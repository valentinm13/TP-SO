#include "../headers/syscalls.h"

pthread_mutex_t mutex_memoria = PTHREAD_MUTEX_INITIALIZER;
uint32_t memoria_disponible = 15024; 

void probar_planificar_lp(){ // Para probar las funciones del planificador
    syscall_INIT_PROC("archivo1",500);
    probar_susp_ready("archivoSUSP1",250);
    syscall_INIT_PROC("archivo3",100);
    probar_susp_ready("archivoSUSP2",1550);
    
}


/************************** INIT PROC **************************/

void syscall_INIT_PROC(char* archivo, uint32_t tamanio){
    t_pcb* proceso = crear_proceso(archivo,tamanio);
    agregar_proceso_a_new(proceso);
}

void agregar_proceso_a_new(t_pcb* proceso){
    pthread_mutex_lock(&mutex_cola_new);
    log_debug(kernel_log, "## (<%d>) Se crea el proceso - %s - Estado: NEW", proceso->pid,proceso->path_archivo);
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



bool intentar_transicionar_a_ready(t_pcb* proceso, t_list* lista) {
    if (solicitar_memoria_para_proceso(proceso)) {
        list_remove(lista, 0); // remover de la lista correcta
        agregar_proceso_a_ready(proceso); // pasar a READY
        return true;
    } 
    return false;
}

void agregar_proceso_a_ready(t_pcb* proceso){
    pthread_mutex_lock(&mutex_cola_ready);
    cambiar_de_estado(proceso,READY);
    list_add(cola_ready,proceso); // FIFO por ahora
    sem_post(&sem_procesos_ready);
    pthread_mutex_unlock(&mutex_cola_ready);
}



/**************************** EXIT ****************************/

void syscall_EXIT(t_pcb* proceso){ /// FALTA IMPLEMENTAR MEMORIA
    //solicitar_liberacion_memoria(proceso);
    cambiar_de_estado(proceso,EXIT);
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


/**************************** SYSCALL IO ************************/

void syscall_IO(t_pcb* proceso,char* nombre_io,uint32_t tiempo) {
    pthread_mutex_lock(&mutex_ios);

    // Verificar si existe una entrada con ese nombre
    if (!dictionary_has_key(IOs,nombre_io)) {
        log_warning(kernel_log, "No existe IO con nombre %s. Proceso %d finaliza.", nombre_io, proceso->pid);
        syscall_EXIT();
        pthread_mutex_unlock(&mutex_ios);
        return;
    }

    // Hay al menos una IO con ese nombre
    t_list* lista_ios = dictionary_get(IOs, nombre_io);
    agregar_proceso_a_blocked_io(proceso);
    //Buscar una IO libre
    t_io* io = encontrar_io_libre(lista_ios);
    if (io != NULL) {
        io->estado = OCUPADO;
        io->proceso_actual = proceso;
        enviar_solicitud_io(proceso->pid,tiempo,io->fd);
        pthread_mutex_unlock(&mutex_ios);
        return;
    }
    // No había IOs libres → el proceso queda en cola_blocked_io esperando
    log_info(kernel_log, "Proceso %d en cola de espera para IO %s.", proceso->pid, nombre_io);
    pthread_mutex_unlock(&mutex_ios);
}

void agregar_proceso_a_blocked_io(t_pcb* proceso){
    pthread_mutex_lock(&mutex_cola_blocked_io);
    cambiar_de_estado(proceso,BLOCKED);
    list_add(cola_blocked_io,proceso);
    pthread_mutex_unlock(&mutex_cola_blocked_io);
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


/********************* FUNCIONES AUXILIARES ***************************/


bool solicitar_memoria_para_proceso(t_pcb* proceso){
    pthread_mutex_lock(&mutex_memoria);
    if (proceso->tamanio <= memoria_disponible) {
        memoria_disponible -= proceso->tamanio;
        pthread_mutex_unlock(&mutex_memoria);
        log_debug(kernel_log, "Memoria asignada a PID %d. Memoria restante: %u", proceso->pid, memoria_disponible);
        return true;
    } else {
        pthread_mutex_unlock(&mutex_memoria);
        log_debug(kernel_log, "No hay memoria suficiente para PID %d. Requiere %u, disponible %u", proceso->pid, proceso->tamanio, memoria_disponible);
        return false;
    }
}

