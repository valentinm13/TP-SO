#include "../headers/conexion_cpu.h"

void atender_CPU(int fd){ 
    while(1){
        int cop_op = recibir_operacion(fd); 
        switch (cop_op){
            case SOLICITUD_INSTRUCCION:
                solicitud_instruccion* solicitud_instruccion = recibir_solicitud_instruccion(fd);
                ejecutar_solicitud_instruccion(solicitud_instruccion->pid,solicitud_instruccion->pc,fd);
                free(solicitud_instruccion);
                break;

            case SOLICITUD_MARCO:
                solicitud_de_marco* solicitud_de_marco = recibir_solicitud_de_marco(fd);
                ejecutar_obtencion_de_marco(solicitud_de_marco->pid,solicitud_de_marco->entrada_nivel,fd);
                free(solicitud_de_marco->entrada_nivel);
                free(solicitud_de_marco);
                break;

            case SOLICITUD_READ:
                solicitud_read* solicitud_read= recibir_solicitud_read(fd);
                ejecutar_solicitud_read(solicitud_read->direccion_fisica,solicitud_read->tamanio,fd);
                free(solicitud_read);
                break;
            
            case SOLICITUD_WRITE:
                solicitud_write* solicitud_write= recibir_solicitud_write(fd);
                ejecutar_solicitud_write(solicitud_write->direccion_fisica,solicitud_write->contenido,fd);
                liberar_solicitud_write(solicitud_write);
                break;
            
            case SOLICITUD_CONTENIDO_PAGINA:
                uint32_t df_contenido_pagina= recibir_solicitud_contenido_pagina(fd);
                ejecutar_solicitud_contenido_pagina(df_contenido_pagina,fd);
                break;
            
            case ACTUALIZACION_PAGINA:
                actualizacion_pagina* actualizacion_pagina = recibir_actualizacion_pagina(fd);
                ejecutar_actualizacion_pagina(actualizacion_pagina->direccion_fisica,actualizacion_pagina->contenido,fd);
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
    if(instruccion != NULL){
        enviar_instruccion(instruccion->codigo,instruccion->parametros,fd);
    }
}

void ejecutar_obtencion_de_marco(uint32_t pid,uint32_t* entradas_por_nivel,int fd){
    t_proceso* proceso = buscar_proceso(pid);
    if(proceso != NULL){
        int marco = obtener_marco_desde_entradas(proceso->tabla_raiz,entradas_por_nivel);
        enviar_marco(marco,fd);
    }
}

void ejecutar_solicitud_read(uint32_t direccion_fisica,uint32_t tamanio,int fd){
    char* contenido = memoria_read(direccion_fisica,tamanio);
    enviar_contenido_read(contenido,fd);
    free(contenido);
}

void ejecutar_solicitud_write(uint32_t direccion_fisica,char* contenido,int fd){
    memoria_write(direccion_fisica,contenido);
    enviar_respuesta_ok(fd);
}

void ejecutar_solicitud_contenido_pagina(uint32_t direccion_fisica, int fd){
    void* contenido_pagina = leer_memoria_fisica(direccion_fisica);
    if(contenido_pagina != NULL){
        enviar_contenido_pagina(TAM_PAGINA,contenido_pagina,fd);
    }
}

void ejecutar_actualizacion_pagina(uint32_t direccion_fisica,void* contenido,int fd){
    actualizar_pagina(direccion_fisica,contenido);
    enviar_respuesta_ok(fd);
}
