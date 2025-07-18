#include "../headers/syscalls.h"


/************************** INIT PROC **************************/

void syscall_INIT_PROC(char* archivo, uint32_t tamanio){
    t_pcb* proceso = crear_pcb(archivo,tamanio);
    pthread_t hilo_init_proc;
    pthread_create(&hilo_init_proc, NULL, ejecutar_init_proc, (void*) proceso);
    pthread_detach(hilo_init_proc); 

}

void* ejecutar_init_proc(void* arg){
    t_pcb* proceso = (t_pcb*) arg;
    agregar_proceso_a_new(proceso);
    return NULL;
}

/**************************** EXIT ****************************/

void syscall_EXIT(t_pcb* proceso, t_cpu* cpu) { 
    t_exit_context* contexto = crear_t_exit_context(proceso,cpu);
    pthread_t hilo_exit;
    pthread_create(&hilo_exit, NULL, ejecutar_exit, (void*) contexto);
    pthread_detach(hilo_exit); 
}

void* ejecutar_exit(void* arg) {
    t_exit_context* contexto = (t_exit_context*) arg;
    t_pcb* proceso = contexto->proceso;
    t_cpu* cpu = contexto->cpu;

    pthread_mutex_lock(&proceso->mutex_estado);
    cambiar_de_estado(proceso, EXIT, false);
    pthread_mutex_unlock(&proceso->mutex_estado);

    if (cpu != NULL) liberar_cpu(cpu,false);  // solo si corresponde

    finalizar_proceso(proceso);

    free(contexto);
    return NULL;
}

void finalizar_proceso(t_pcb* proceso) {
    if (!solicitar_eliminar_memoria(proceso))
        log_error(kernel_log, "Error al intentar eliminar de memoria al proceso %d", proceso->pid);

    log_info(kernel_log, "## (<%d>) - Finaliza el proceso", proceso->pid);
    log_metricas_proceso(proceso);
    eliminar_pcb(proceso);
    intentar_iniciar_procesos();
}

t_exit_context* crear_t_exit_context(t_pcb* proceso, t_cpu* cpu){
    t_exit_context* contexto = malloc(sizeof(t_exit_context));
    contexto->proceso = proceso;
    contexto->cpu = cpu;
    return contexto;
}

/**************************** SYSCALL IO ************************/

void syscall_IO(t_pcb* proceso, t_cpu* cpu, char* nombre_io, uint32_t tiempo) {
    t_syscall_io_context* ctx = crear_t_syscall_io_context(proceso, cpu, nombre_io, tiempo);

    pthread_t hilo_io;
    pthread_create(&hilo_io, NULL, syscall_IO_hilo, ctx);
    pthread_detach(hilo_io);
}

void* syscall_IO_hilo(void* arg) {
    t_syscall_io_context* ctx = (t_syscall_io_context*) arg;

    ejecutar_io(ctx->proceso, ctx->cpu, ctx->nombre_io, ctx->tiempo);

    eliminar_t_syscall_io_context(ctx);
    return NULL;
}

void ejecutar_io(t_pcb* proceso, t_cpu* cpu, char* nombre_io, uint32_t tiempo) {
    pthread_mutex_lock(&mutex_ios);

    if (!dictionary_has_key(IOs, nombre_io)) {
        log_warning(kernel_log, "No existe IO con nombre %s. Proceso %d finaliza.", nombre_io, proceso->pid);
        pthread_mutex_unlock(&mutex_ios);
        syscall_EXIT(proceso, cpu);  // Puede liberar CPU si no es NULL
        return;
    }

    agregar_proceso_a_blocked_io(proceso, nombre_io, tiempo);

    if (cpu != NULL) liberar_cpu(cpu,false); // Solo si se pasó CPU

    log_info(kernel_log, "## (%d) - Bloqueado por IO: %s", proceso->pid, nombre_io);

    t_list* lista_ios = dictionary_get(IOs, nombre_io);
    t_io* io = encontrar_io_libre(lista_ios);

    if (io != NULL) {
        pthread_mutex_lock(&mutex_cola_blocked_io);
        bloqueado_io* bloqueado = encontrar_bloqueado_io(proceso);
        bloqueado->estado = OCUPADO;
        pthread_mutex_unlock(&mutex_cola_blocked_io);

        ocupar_io(io, proceso);
        enviar_solicitud_io(proceso->pid, tiempo, io->fd);

        log_debug(kernel_log, "Proceso %d se envió a IO %s [%d].", proceso->pid, io->nombre, io->fd);
    } else {
        log_debug(kernel_log, "Proceso %d en cola de espera para IO %s.", proceso->pid, nombre_io);
    }

    pthread_mutex_unlock(&mutex_ios);
}


t_syscall_io_context* crear_t_syscall_io_context(t_pcb* proceso, t_cpu* cpu, char* nombre_io, uint32_t tiempo) {
    t_syscall_io_context* ctx = malloc(sizeof(t_syscall_io_context));
    ctx->proceso = proceso;
    ctx->cpu = cpu;
    ctx->nombre_io = strdup(nombre_io); 
    ctx->tiempo = tiempo;
    return ctx;
}

void eliminar_t_syscall_io_context(t_syscall_io_context* ctx) {
    if (ctx) {
        free(ctx->nombre_io); 
        free(ctx);
    }
}

/**************************** SYSCALL DUMP MEMORY ************************/

void syscall_DUMP_MEMORY(t_pcb* proceso, t_cpu* cpu) {
    t_syscall_dump_context* ctx = crear_t_syscall_dump_context(proceso, cpu);
    pthread_t hilo_dump;
    pthread_create(&hilo_dump, NULL, ejecutar_dump_memory, ctx);
    pthread_detach(hilo_dump);
}

void* ejecutar_dump_memory(void* arg) {
    t_syscall_dump_context* ctx = (t_syscall_dump_context*) arg;

    pthread_mutex_lock(&ctx->proceso->mutex_estado); 
    cambiar_de_estado(ctx->proceso, BLOCKED, false);
    pthread_mutex_unlock(&ctx->proceso->mutex_estado);

    if (ctx->cpu != NULL) liberar_cpu(ctx->cpu,false);  // Liberar CPU si fue pasada

    ejecutar_con_conexion_memoria(ctx->proceso, callback_dump_proceso, "realizar MEMORY-DUMP", handler_resultado_dump);

    free(ctx);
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
        syscall_EXIT(proceso,NULL);
}

t_syscall_dump_context* crear_t_syscall_dump_context(t_pcb* proceso, t_cpu* cpu) {
    t_syscall_dump_context* ctx = malloc(sizeof(t_syscall_dump_context));
    ctx->proceso = proceso;
    ctx->cpu = cpu;
    return ctx;
}
