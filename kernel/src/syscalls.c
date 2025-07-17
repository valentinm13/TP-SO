#include "../headers/syscalls.h"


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
    pthread_mutex_lock(&proceso->mutex_estado);
    cambiar_de_estado(proceso,EXIT,false);
    pthread_mutex_unlock(&proceso->mutex_estado);
    if(!solicitar_eliminar_memoria(proceso)) log_error(kernel_log,"Error al intentar eliminar de memoria al proceso %d", proceso->pid);
    log_info(kernel_log, "## (<%d>) - Finaliza el proceso",proceso->pid);
    log_metricas_proceso(proceso);
    eliminar_pcb(proceso);
    intentar_iniciar_procesos();
    return NULL;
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

    if (!dictionary_has_key(IOs,nombre_io)) {
        log_warning(kernel_log, "No existe IO con nombre %s. Proceso %d finaliza.", nombre_io, proceso->pid);
        syscall_EXIT(proceso);
        pthread_mutex_unlock(&mutex_ios);
        return;
    }

    agregar_proceso_a_blocked_io(proceso,nombre_io,tiempo);
    log_info(kernel_log, "## (%d) - Bloqueado por IO: %s", proceso->pid, nombre_io);

    // Hay al menos una IO con ese nombre
    t_list* lista_ios = dictionary_get(IOs, nombre_io);
    //Buscar una IO libre
    t_io* io = encontrar_io_libre(lista_ios);
    if (io != NULL) {
        pthread_mutex_lock(&mutex_cola_blocked_io);
        bloqueado_io* bloqueado = encontrar_bloqueado_io(proceso);
        bloqueado->estado = OCUPADO;
        pthread_mutex_unlock(&mutex_cola_blocked_io);
        ocupar_io(io,proceso);
        enviar_solicitud_io(proceso->pid,tiempo,io->fd);
        log_debug(kernel_log, "Proceso %d se envio a IO %s [%d].", proceso->pid,io->nombre,io->fd);
        pthread_mutex_unlock(&mutex_ios);

        return;
    }
    // No había IOs libres → el proceso queda en cola_blocked_io esperando
    log_debug(kernel_log, "Proceso %d en cola de espera para IO %s.", proceso->pid, nombre_io);
    pthread_mutex_unlock(&mutex_ios);
}

/**************************** SYSCALL DUMP MEMORY ************************/

void syscall_DUMP_MEMORY(t_pcb* proceso){
    pthread_t hilo_dump;
    pthread_create(&hilo_dump, NULL, realizar_dump_memory, (void*) proceso);
    pthread_detach(hilo_dump); 
}


void* realizar_dump_memory(void* arg) {
    t_pcb* proceso = (t_pcb*) arg;
    pthread_mutex_lock(&proceso->mutex_estado); 
    cambiar_de_estado(proceso, BLOCKED,false);
    pthread_mutex_unlock(&proceso->mutex_estado);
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

/**************************** DESALOJO DE PROCESO ************************/
