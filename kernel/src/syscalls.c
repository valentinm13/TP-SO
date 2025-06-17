#include "../headers/syscalls.h"

void probar_planificar_lp(){ // Para probar las funciones del planificador
    esperar_enter();
    // probar_susp_ready("archivoSUSP1",250);
    syscall_INIT_PROC("archivo0",200);
    syscall_INIT_PROC("archivo1",100);
    syscall_INIT_PROC("archivo2",200);
    syscall_INIT_PROC("archivo3",200);
    // syscall_INIT_PROC("archivo4",200);
    // syscall_INIT_PROC("archivo3",2600);
    // probar_susp_ready("archivoSUSP2",100);
}

void probar_io(){ // Para probar las la syscall io
    esperar_enter();
    t_pcb* proceso1 = crear_pcb("archivo1",500);
    // t_pcb* proceso2 = crear_pcb("archivo1",500);
    t_pcb* proceso3 = crear_pcb("archivo1",500);
    t_pcb* proceso4 = crear_pcb("archivo1",500);
    syscall_IO(proceso1,"MOUSE",99999);
    //syscall_IO(proceso1,"IMPRESORA",5010000);
    //syscall_IO(proceso2,"TECLADO",5009999);
    syscall_IO(proceso3,"MOUSE",5001999);
    syscall_IO(proceso4,"MOUSE",5000000);
}

/************************** INIT PROC **************************/

void syscall_INIT_PROC(char* archivo, uint32_t tamanio){
    t_pcb* proceso = crear_pcb(archivo,tamanio);
    pthread_t hilo_init_proc;
    pthread_create(&hilo_init_proc, NULL, realizar_init_proc, (void*) proceso);
    pthread_detach(hilo_init_proc); 

}

void* realizar_init_proc(void* arg){
    t_pcb* proceso = (t_pcb*) arg;
    agregar_proceso_a_new(proceso);
    return NULL;
}

/**************************** EXIT ****************************/

void syscall_EXIT(t_pcb* proceso){ 
    pthread_t hilo_exit;
    pthread_create(&hilo_exit, NULL, realizar_exit, (void*) proceso);
    pthread_detach(hilo_exit); 
}

void* realizar_exit(void *arg){
    t_pcb* proceso = (t_pcb*) arg;
    cambiar_de_estado(proceso,EXIT);
    if(!solicitar_eliminar_memoria(proceso)) log_error(kernel_log,"Error al intentar eliminar de memoria al proceso %d", proceso->pid);
    log_info(kernel_log, "## (<%d>) - Finaliza el proceso",proceso->pid);
    log_metricas_proceso(proceso);
    eliminar_pcb(proceso);
    intentar_iniciar_procesos();
    return NULL;
}

void intentar_iniciar_procesos() {
    while (true) {
        t_pcb* proceso = NULL;
        t_list* lista_origen = NULL;

        if (!obtener_proceso_a_iniciar(&proceso, &lista_origen)) {
            log_trace(kernel_log, "NEW y SUSP_READY vacías, no hay procesos para iniciar.");
            break;
        }

        if (!intentar_cargar_en_memoria_y_ready(lista_origen, proceso)) {
            log_warning(kernel_log, "No se pudo cargar el proceso %d en memoria, deteniendo intento de inicio.", proceso->pid);
            break;
        }
    }
}

bool obtener_proceso_a_iniciar(t_pcb** proceso, t_list** lista_origen) {
    pthread_mutex_lock(&mutex_cola_susp_ready);
    if (!list_is_empty(cola_susp_ready)) {
        *proceso = list_get(cola_susp_ready, 0);
        *lista_origen = cola_susp_ready;
        pthread_mutex_unlock(&mutex_cola_susp_ready);
        return true;
    }
    pthread_mutex_unlock(&mutex_cola_susp_ready);

    pthread_mutex_lock(&mutex_cola_new);
    if (!list_is_empty(cola_new)) {
        *proceso = list_get(cola_new, 0);
        *lista_origen = cola_new;
        pthread_mutex_unlock(&mutex_cola_new);
        return true;
    }
    pthread_mutex_unlock(&mutex_cola_new);

    return false;
}


/**************************** SYSCALL IO ************************/

void syscall_IO(t_pcb* proceso,char* nombre_io, uint32_t tiempo) {
    t_syscall_io_args* args = crear_t_syscall_io_args(proceso,nombre_io,tiempo);
    pthread_t hilo_io;
    pthread_create(&hilo_io, NULL, syscall_IO_hilo, args);
    pthread_detach(hilo_io);
}

void* syscall_IO_hilo(void* arg) {
    t_syscall_io_args* args = (t_syscall_io_args*) arg;

    realizar_io(args->proceso, args->nombre_io, args->tiempo);

    eliminar_t_syscall_io_args(args);
    return NULL;
}

void realizar_io(t_pcb* proceso,char* nombre_io,uint32_t tiempo) {
    pthread_mutex_lock(&mutex_ios);

    // Verificar si existe una entrada con ese nombre
    if (!dictionary_has_key(IOs,nombre_io)) {
        log_warning(kernel_log, "No existe IO con nombre %s. Proceso %d finaliza.", nombre_io, proceso->pid);
        syscall_EXIT(proceso);
        pthread_mutex_unlock(&mutex_ios);
        return;
    }

    agregar_proceso_a_blocked_io(proceso,nombre_io,tiempo);

    // Hay al menos una IO con ese nombre
    t_list* lista_ios = dictionary_get(IOs, nombre_io);
    //Buscar una IO libre
    t_io* io = encontrar_io_libre(lista_ios);
    if (io != NULL) {
        pthread_mutex_lock(&mutex_cola_blocked_io);
        bloqueado_io* bloqueado = encontrar_bloqueado_io(proceso);
        bloqueado->estado = OCUPADO;
        pthread_mutex_unlock(&mutex_cola_blocked_io);
        io->estado = OCUPADO;
        io->proceso_actual = proceso;
        enviar_solicitud_io(proceso->pid,tiempo,io->fd);
        log_debug(kernel_log, "Proceso %d se envio a IO %s [%d].", proceso->pid,io->nombre,io->fd);
        pthread_mutex_unlock(&mutex_ios);
        return;
    }
    // No había IOs libres → el proceso queda en cola_blocked_io esperando
    log_debug(kernel_log, "Proceso %d en cola de espera para IO %s.", proceso->pid, nombre_io);
    pthread_mutex_unlock(&mutex_ios);
}

/********************** PRUEBA PARA SUSP. READY *********************/
void probar_susp_ready(char* archivo,uint32_t tamanio){
    t_pcb* proceso = crear_pcb(archivo,tamanio);
    proceso->estado_actual = SUSP_READY;
    log_info(kernel_log, "## (<%d>) Se crea el proceso - Estado: SUSP_READY ", proceso->pid);
    log_debug(kernel_log,"Proceso <%d> - archivo: %s", proceso->pid, proceso->file_name);
    agregar_proceso_a_susp_ready(proceso);
}

/**************************** SYSCALL DUMP MEMORY ************************/

void syscall_DUMP_MEMORY(t_pcb* proceso){
    pthread_t hilo_dump;
    pthread_create(&hilo_dump, NULL, realizar_dump_memory, (void*) proceso);
    pthread_detach(hilo_dump); 
}


void* realizar_dump_memory(void* arg) {
    t_pcb* proceso = (t_pcb*) arg; 
    cambiar_de_estado(proceso, BLOCKED);
    ejecutar_con_conexion_memoria(proceso, callback_dump_proceso, "realizar MEMORY-DUMP",handler_resultado_dump);
    return NULL;
}   

bool callback_dump_proceso(int fd, t_pcb* proceso) {
    enviar_solicitud_memory_dump(proceso->pid, fd);
    return recibir_respuesta_ok(fd);
}

void handler_resultado_dump(t_pcb* proceso, bool exito) {
    if (exito)
        cambiar_proceso_a_ready_correspondiente(proceso);
    else
        syscall_EXIT(proceso);
}

// Funciones para agregar a lista

void agregar_proceso_a_new(t_pcb* proceso){
    pthread_mutex_lock(&mutex_cola_new);
    log_debug(kernel_log, "## (<%d>) Se crea el proceso - %s - Estado: NEW", proceso->pid,proceso->file_name);
    list_add(cola_new, proceso);
    manejar_planificacion_new(proceso);
    pthread_mutex_unlock(&mutex_cola_new);
}

void manejar_planificacion_new(t_pcb* proceso) {
    pthread_mutex_lock(&mutex_cola_susp_ready);

    bool susp_ready_vacia = list_is_empty(cola_susp_ready);
    if (susp_ready_vacia) {
        aplicar_algoritmo_planificacion(cola_new, proceso);
    } else if (strcmp(ALGORITMO_COLA_NEW, "PMCP") == 0) {
        ordenar_cola_PMCP(cola_new);
    }

    pthread_mutex_unlock(&mutex_cola_susp_ready);
}

void aplicar_algoritmo_planificacion(t_list* lista, t_pcb* proceso){
    if (strcmp(ALGORITMO_COLA_NEW, "PMCP") == 0) {
        ordenar_cola_PMCP(lista);
        if (es_el_proceso_mas_chico(proceso, lista)) {
            intentar_cargar_en_memoria_y_ready(lista, proceso);
        }
    } else if (strcmp(ALGORITMO_COLA_NEW, "FIFO") == 0 && list_size(lista) == 1) {
        intentar_cargar_en_memoria_y_ready(lista, proceso);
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
    cambiar_de_estado(proceso,READY);
    list_add(cola_ready,proceso);
    sem_post(&sem_procesos_ready);
    pthread_mutex_unlock(&mutex_cola_ready);
}

void agregar_proceso_a_susp_ready(t_pcb* proceso){
    pthread_mutex_lock(&mutex_cola_susp_ready);
    cambiar_de_estado(proceso,SUSP_READY);
    list_add(cola_susp_ready, proceso);
    aplicar_algoritmo_planificacion(cola_susp_ready,proceso);
    pthread_mutex_unlock(&mutex_cola_susp_ready);
}

void agregar_proceso_a_blocked_io(t_pcb* proceso,char* nombre_io, uint32_t tiempo){
    pthread_mutex_lock(&mutex_cola_blocked_io);
    cambiar_de_estado(proceso,BLOCKED);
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