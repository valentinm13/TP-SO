#include "../headers/conexion_kernel.h"


void atender_kernel(int fd){
    while(1){
        int cop_op = recibir_operacion(fd);
        switch (cop_op){
            case SOLICITUD_NUEVO_PROCESO:
                solicitud_nuevo_proceso* solicitud_nuevo_proceso = recibir_solicitud_nuevo_proceso(fd);
                log_info(memoria_log,"Solicitud de nuevo proceso recibida de pid:%d",solicitud_nuevo_proceso->pid);
                nuevo_proceso_en_memoria(solicitud_nuevo_proceso->pid,solicitud_nuevo_proceso->tamanio,solicitud_nuevo_proceso->file_name,fd);
                liberar_solicitud_nuevo_proceso(solicitud_nuevo_proceso);
                break;
            case SOLICITUD_FINALIZAR_PROCESO:
                uint32_t pid_finalizacion = recibir_solicitud_finalizacion_proceso(fd);
                log_info(memoria_log,"Solicitud de finalizacion de proceso recibida de pid:%d",pid_finalizacion);
                eliminar_proceso_en_memoria(pid_finalizacion,fd);
                break;

            case MEMORY_DUMP: 
                uint32_t pid_memory_dump = recibir_solicitud_memory_dump(fd);
                log_info(memoria_log,"MEMORY DUMP recibida de pid:%d",pid_memory_dump);
                realizar_memory_dump(uint32_t pid,int fd);
                break;

            case SOLICITUD_SUSPENSION_PROCESO: 
                uint32_t pid_susp = recibir_solicitud_suspension_proceso(fd);
                log_info(memoria_log,"Suspendiendo proceso<%d>",pid_susp);
                realizar_suspension_proceso(pid_susp,fd);
                break;

            case SOLICITUD_DES_SUSPENSION_PROCESO: 
                uint32_t pid_des_susp = recibir_solicitud_des_suspension_proceso(fd);
                log_info(memoria_log,"Des-suspendiendo proceso<%d>",pid_des_susp);
                realizar_des_suspension_proceso(pid_des_susp,fd);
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

void atender_solicitud_de_instruccion(int fd){
    log_debug(memoria_log,"CPU pide instrucción");
    solicitud_memoria* solicitud = recibir_solicitud_instruccion(fd);
    log_debug(memoria_log,"Recibida la solicitud PC %d, y PID %d", solicitud->pc, solicitud->pid);
    t_proceso* proceso = buscar_proceso(solicitud->pid);
    t_instruccion* instruccion = list_get(proceso->instrucciones,solicitud->pc);
    enviar_instruccion(instruccion->codigo,instruccion->parametros,fd);
    free(solicitud);
}
