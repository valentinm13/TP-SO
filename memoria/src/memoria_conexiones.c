#include "../headers/memoria_conexiones.h"

void iniciar_conexiones(){
    int fd_escucha = iniciar_servidor(PUERTO_ESCUCHA,memoria_log,"MEMORIA"); 
    aceptar_conexiones_multihilo(crear_args_servidor(memoria_log,fd_escucha,manejar_cliente));
}

void* manejar_cliente(void* arg) {
    int fd = *(int*)arg;
    free(arg);
    log_debug(memoria_log,"Atendiendo cliente con fd:%d", fd);
    op_code op_code = recibir_handshake_memoria(fd);
    switch (op_code){
        case HANDSHAKE_CPU_MEMORIA:
            atender_CPU(fd);
            break;
        case HANDSHAKE_KERNEL_MEMORIA:
            atender_kernel(fd);
            break;      
        default:
            break;
    }
    return NULL;
}

op_code recibir_handshake_memoria(int fd_cliente){
     op_code respuesta = recibir_operacion(fd_cliente);
     if(respuesta == HANDSHAKE_CPU_MEMORIA){
        enviar_handshake_cpu_memoria(TAM_PAGINA,CANTIDAD_NIVELES,fd_cliente,memoria_log);
        return HANDSHAKE_CPU_MEMORIA;
     }
     if(respuesta == HANDSHAKE_KERNEL_MEMORIA){
        enviar_respuesta_handshake_ok(memoria_log,fd_cliente,"Kernel");
        return HANDSHAKE_KERNEL_MEMORIA;
     }
     else{
        enviar_respuesta_handshake_error(memoria_log,fd_cliente);
        return ERROR;
     }
}

void atender_CPU(int fd_cliente){ 
    while(1){
        int cop_op = recibir_operacion(fd_cliente); 
        switch (cop_op){
            case SOLICITUD_INSTRUCCION:
                atender_solicitud_de_instruccion(fd_cliente);
                break;

            case ERROR:
                log_error(memoria_log,"El cliente CPU con el fd : %d se ha desconectado ....",fd_cliente);
                return;
                break;
            default:
                log_error(memoria_log,"Operacion desconocida.Enviada por CPU en el fd: %d",fd_cliente);
                break;
        }
    }
}

void atender_kernel(int fd_cliente){
    while(1){
        int cop_op = recibir_operacion(fd_cliente);
        switch (cop_op){
            case SOLICITUD_NUEVO_PROCESO:
                solicitud_nuevo_proceso* solicitud_nuevo_proceso = recibir_solicitud_nuevo_proceso(fd_cliente);
                reservar_memoria_para_proceso(solicitud_nuevo_proceso,fd_cliente);
                liberar_solicitud_nuevo_proceso(solicitud_nuevo_proceso);
                break;
            case SOLICITUD_FINALIZAR_PROCESO:
                liberar_memoria_proceso(recibir_solicitud_finalizacion_proceso(fd_cliente),fd_cliente);
                break;
            case ERROR:
                log_error(memoria_log,"El cliente Kernel con el fd : %d se ha desconectado ....",fd_cliente);
                return;
                break;
            default:
                log_error(memoria_log,"Operacion desconocida.Enviada por Kernel en el fd: %d",fd_cliente);
                break;
        }
    }
}

void atender_solicitud_de_instruccion(int fd_cliente){
    log_debug(memoria_log,"CPU pide instrucción");
    solicitud_memoria* solicitud = recibir_solicitud_instruccion(fd_cliente);
    log_debug(memoria_log,"Recibida la solicitud PC %d, y PID %d", solicitud->pc, solicitud->pid);

    t_instruccion* instruccion_mock = malloc(sizeof(t_instruccion));
    instruccion_mock->parametros = list_create();
    instruccion_mock->codigo = 0;
    if(solicitud->pc == 2)
        instruccion_mock->codigo = 7;

    log_debug(memoria_log,"Enviando la instruccion codigo %d", instruccion_mock->codigo);
    enviar_instruccion(instruccion_mock->codigo, instruccion_mock->parametros, fd_cliente);
}

void reservar_memoria_para_proceso(solicitud_nuevo_proceso* solicitud_nuevo_proceso, int fd) {
    if(memoria_disponible() < solicitud_nuevo_proceso->tamanio) {
        log_error(memoria_log, "No hay memoria suficiente para PID %d. Requiere %u, disponible %u", solicitud_nuevo_proceso->pid, solicitud_nuevo_proceso->tamanio, memoria_disponible());
        enviar_respuesta_error(fd);
    }
    else {
        cargar_en_memoria(solicitud_nuevo_proceso->pid, solicitud_nuevo_proceso->tamanio, solicitud_nuevo_proceso->file_name);
        enviar_respuesta_ok(fd);
    }
}

void liberar_memoria_proceso(uint32_t pid,int fd_cliente) {
    log_info(memoria_log,"El cliente Kernel[%d] solicita finalizar proceso[PID:%d]",fd_cliente,pid);
    sacar_de_memoria(pid);
    enviar_respuesta_ok(fd_cliente);
}