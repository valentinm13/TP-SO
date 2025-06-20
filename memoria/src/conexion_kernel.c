#include "../headers/conexion_kernel.h"


void atender_kernel(int fd){
    while(1){
        int cop_op = recibir_operacion(fd);
        switch (cop_op){
            case SOLICITUD_NUEVO_PROCESO:
                solicitud_nuevo_proceso* solicitud_nuevo_proceso = recibir_solicitud_nuevo_proceso(fd);
                log_info(memoria_log,"Solicitud de nuevo proceso recibida de pid: %d",solicitud_nuevo_proceso->pid);
                nuevo_proceso_en_memoria(solicitud_nuevo_proceso->pid, solicitud_nuevo_proceso->tamanio, solicitud_nuevo_proceso->file_name, fd);
                liberar_solicitud_nuevo_proceso(solicitud_nuevo_proceso);
                break;
            case SOLICITUD_FINALIZAR_PROCESO:
                uint32_t pid_finalizacion = recibir_solicitud_finalizacion_proceso(fd);
                log_info(memoria_log,"Solicitud de finalizacion de proceso recibida de pid:%d",pid_finalizacion);
                ejecutar_finalizacion_proceso_en_memoria(pid_finalizacion,fd);
                break;

            case MEMORY_DUMP: 
                uint32_t pid_memory_dump = recibir_solicitud_memory_dump(fd);
                log_info(memoria_log,"MEMORY DUMP recibida de pid:%d",pid_memory_dump);
                ejecutar_memory_dump(pid_memory_dump,fd);
                break;

            case SOLICITUD_SUSPENSION_PROCESO: 
                uint32_t pid_susp = recibir_solicitud_suspension_proceso(fd);
                log_info(memoria_log,"Suspendiendo proceso<%d>",pid_susp);
                ejecutar_suspension_proceso(pid_susp,fd);
                break;

            case SOLICITUD_DES_SUSPENSION_PROCESO: 
                uint32_t pid_des_susp = recibir_solicitud_des_suspension_proceso(fd);
                log_info(memoria_log,"Des-suspendiendo proceso<%d>",pid_des_susp);
                ejecutar_des_suspension_proceso(pid_des_susp,fd);
                break;
                
            case ERROR:
                log_error(memoria_log,"El cliente Kernel con el fd : %d se ha desconectado ....",fd);
                return;
                break;
            default:
                log_error(memoria_log,"Operacion desconocida.Enviada por Kernel en el fd: %d",fd);
                break;
        }
    }
}

void nuevo_proceso_en_memoria(uint32_t pid, uint32_t tamanio, char* nombre_archivo,int fd){
    if(memoria_max_por_proceso >= tamanio){
        if(hay_memoria_suficiente(tamanio)){
        crear_proceso_en_memoria(pid,tamanio,nombre_archivo);
        enviar_respuesta_ok(fd);
        }
        else{
            log_warning(memoria_log,"No hay suficiente memoria disponible para iniciar el proceso<%d>",pid);
            enviar_respuesta_error(fd);
        }
    }
    else{
        log_warning(memoria_log,"EL proceso<%d> supera el tamanio maximo que es posible para un proceso",pid);
        enviar_respuesta_error(fd);
    }
}

void ejecutar_finalizacion_proceso_en_memoria(uint32_t pid,int fd){
    t_proceso* proceso = buscar_proceso(pid);
    if(proceso != NULL){
        eliminar_proceso_memoria(proceso);
        enviar_respuesta_ok(fd);
        return;
    }
    enviar_respuesta_error(fd);
}

void ejecutar_memory_dump(uint32_t pid,int fd){
    t_proceso* proceso = buscar_proceso(pid);
    if (proceso == NULL) {
        log_error(memoria_log, "No se encontró el proceso con PID %d", pid);
        return;
    }
    memory_dump(proceso);
    enviar_respuesta_ok(fd);
}

void ejecutar_suspension_proceso(uint32_t pid,int fd){
    t_proceso* proceso = buscar_proceso(pid);
    if (proceso == NULL) {
        log_error(memoria_log, "No se encontró el proceso con PID %d", pid);
        return;
    }
    suspender_proceso(proceso);
    enviar_respuesta_ok(fd);
}

void ejecutar_des_suspension_proceso(uint32_t pid,int fd){
    t_proceso* proceso = buscar_proceso(pid);
    if (proceso == NULL) {
        log_error(memoria_log, "No se encontró el proceso con PID %d", pid);
        return;
    }
    des_suspender_proceso(proceso);
    enviar_respuesta_ok(fd);
}

