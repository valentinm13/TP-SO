#include "../headers/conexion_cpu.h"

void atender_CPU(int fd){ 
    while(1){
        int cop_op = recibir_operacion(fd); 
        switch (cop_op){
            case SOLICITUD_INSTRUCCION:
                solicitud_instruccion* solicitud_instruccion = recibir_solicitud_instruccion(fd);
                log_debug(memoria_log,"Se solicito intruccion:%d - PID<%d>",solicitud_instruccion->pc,solicitud_instruccion->pid);
                ejecutar_solicitud_instruccion(solicitud_instruccion->pid,solicitud_instruccion->pc,fd);
                free(solicitud_instruccion);
                break;

            case SOLICITUD_MARCO:
                solicitud_de_marco* solicitud_de_marco = recibir_solicitud_de_marco(fd);
                log_debug(memoria_log,"Se solicito marco - PID<%d>",solicitud_de_marco->pid);
                ejecutar_obtencion_de_marco(solicitud_de_marco->pid,solicitud_de_marco->entrada_nivel,fd);
                free(solicitud_de_marco->entrada_nivel);
                free(solicitud_de_marco);
                break;

            case SOLICITUD_READ:
                solicitud_read* solicitud_read= recibir_solicitud_read(fd);
                log_debug(memoria_log,"Se solicito READ:%d - PID<%d>",solicitud_read->direccion_fisica,solicitud_read->pid);
                log_info(memoria_log,"## PID: %d - Lectura - Dir. Física: %d - Tamaño: %d", solicitud_read->pid, solicitud_read->direccion_fisica, solicitud_read->tamanio);
                
                ejecutar_solicitud_read(solicitud_read->pid, solicitud_read->direccion_fisica,solicitud_read->tamanio,fd);
                free(solicitud_read);
                break;
            
            case SOLICITUD_WRITE:
                solicitud_write* solicitud_write= recibir_solicitud_write(fd);
                log_debug(memoria_log,"Se solicito WRITE:%d - PID<%d>",solicitud_write->direccion_fisica,solicitud_write->pid);
                uint32_t tamanio = strlen(solicitud_write->contenido);
                log_info(memoria_log,"## PID: %d - Escritura - Dir. Física: %d - Tamaño: %d", solicitud_write->pid, solicitud_write->direccion_fisica, tamanio);
                ejecutar_solicitud_write(solicitud_write->pid,solicitud_write->direccion_fisica,solicitud_write->contenido,fd);
                liberar_solicitud_write(solicitud_write);
                break;
            
            case SOLICITUD_CONTENIDO_PAGINA:
                solicitud_contenido_pagina* solicitud_contenido = recibir_solicitud_contenido_pagina(fd);
                log_debug(memoria_log,"Se solicito CONTENIDO PAGINA:%d - PID<%d>",solicitud_contenido->direccion_fisica,solicitud_contenido->pid);
                log_info(memoria_log,"## PID: %d - Lectura - Dir. Física: %d - Tamaño: %d", solicitud_contenido->pid, solicitud_contenido->direccion_fisica, TAM_PAGINA);
                ejecutar_solicitud_contenido_pagina(solicitud_contenido->pid,solicitud_contenido->direccion_fisica,fd);
                free(solicitud_contenido);
                break;
            
            case ACTUALIZACION_PAGINA:
                actualizacion_pagina* actualizacion_pagina = recibir_actualizacion_pagina(fd);
                log_debug(memoria_log,"Se solicito ACTUALIZACION PAGINA:%d - PID<%d>",actualizacion_pagina->direccion_fisica,actualizacion_pagina->pid);
                log_info(memoria_log,"## PID: %d - Escritura - Dir. Física: %d - Tamaño: %d", actualizacion_pagina->pid, actualizacion_pagina->direccion_fisica, TAM_PAGINA);
                ejecutar_actualizacion_pagina(actualizacion_pagina->pid,actualizacion_pagina->direccion_fisica,actualizacion_pagina->contenido,fd);
                liberar_actualizacion_pagina(actualizacion_pagina);
                break;

            case ERROR:
                log_error(memoria_log,"El cliente CPU con el fd : %d se ha desconectado ....",fd);
                return;
                
            default:
                log_error(memoria_log,"Operacion desconocida.Enviada por CPU en el fd: %d",fd);
                break;
        }
    }
}

void ejecutar_solicitud_instruccion(uint32_t pid, uint32_t pc, int fd){
    t_instruccion* instruccion = obtener_instruccion(pid,pc);
    t_proceso* proceso = buscar_proceso(pid);
    if(instruccion != NULL && proceso!= NULL){
        proceso->metricas->instrucciones_solicitadas++;
        char* paramstring = string_new();
        if (instruccion->parametros != NULL)
            for (int i = 0; instruccion->parametros[i] != NULL; i++)
                string_append_with_format(&paramstring, " %s", instruccion->parametros[i]);

        char* logstring = string_from_format("%s %s", instruccion->codigo, paramstring);
        log_info(memoria_log, "## PID: %d - Obtener instrucción: %d - Instrucción: %s", pid, pc, logstring);
        free(paramstring);
        free(logstring);
        usleep(RETARDO_MEMORIA*1000);
        enviar_instruccion(instruccion->codigo,instruccion->parametros,fd);
    }
}

void ejecutar_obtencion_de_marco(uint32_t pid,uint32_t* entradas_por_nivel,int fd){
    t_proceso* proceso = buscar_proceso(pid);
    if(proceso != NULL){
        int marco = obtener_marco_desde_entradas(proceso->tabla_raiz,entradas_por_nivel);
        proceso->metricas->accesos_tablas += CANTIDAD_NIVELES;
        usleep(RETARDO_MEMORIA*CANTIDAD_NIVELES*1000);
        enviar_marco(marco,fd);
    }
}

void ejecutar_solicitud_read(uint32_t pid, uint32_t direccion_fisica,uint32_t tamanio,int fd){
    char* contenido = memoria_read(direccion_fisica,tamanio);
    t_proceso* proceso = buscar_proceso(pid);
    if(contenido != NULL && proceso != NULL){
        proceso->metricas->lecturas++;
        usleep(RETARDO_MEMORIA*1000);
        enviar_contenido_read(contenido,fd);
        free(contenido);
    }
}

void ejecutar_solicitud_write(uint32_t pid, uint32_t direccion_fisica,char* contenido,int fd){
    memoria_write(direccion_fisica,contenido);
    t_proceso* proceso = buscar_proceso(pid);
    if(proceso!=NULL){
        proceso->metricas->escrituras++;
        usleep(RETARDO_MEMORIA*1000);
        enviar_respuesta_ok(fd);
    }
}

void ejecutar_solicitud_contenido_pagina(uint32_t pid, uint32_t direccion_fisica, int fd){
    void* contenido_pagina = leer_memoria_fisica(direccion_fisica);
    t_proceso* proceso = buscar_proceso(pid);
    if(contenido_pagina != NULL && proceso != NULL){
        proceso->metricas->lecturas++;
        usleep(RETARDO_MEMORIA*1000);
        enviar_contenido_pagina(TAM_PAGINA,contenido_pagina,fd);
    }
}

void ejecutar_actualizacion_pagina(uint32_t pid, uint32_t direccion_fisica,void* contenido,int fd){
    actualizar_pagina(direccion_fisica,contenido);
    t_proceso* proceso = buscar_proceso(pid);
    if(proceso!=NULL){
        proceso->metricas->escrituras++;
        usleep(RETARDO_MEMORIA*1000);
        enviar_respuesta_ok(fd);
    }
}
