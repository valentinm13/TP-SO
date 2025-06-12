#include "../headers/memoria_usuario.h"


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

void crear_proceso_en_memoria(uint32_t pid, uint32_t tamanio, char* nombre_archivo){
    t_proceso* proceso = crear_proceso(pid,tamanio);
    proceso->instrucciones = parsear_instrucciones(nombre_archivo);
    agregar_proceso(proceso);
    int* marcos = reservar_marcos_para_proceso(proceso);
    asignar_tablas_para_proceso(proceso,marcos);
    loggear_tablas(proceso->tabla_raiz,1,0);
    free(marcos);
}


void eliminar_proceso_en_memoria(uint32_t pid,int fd){
    t_proceso* proceso = buscar_proceso(pid);
    if(proceso != NULL){
        liberar_instrucciones(proceso);
        liberar_memoria_proceso(proceso);
        liberar_paginas_en_swap(proceso);
        free(proceso);
        enviar_respuesta_ok(fd);
        return;
    }
    enviar_respuesta_error(fd);
}

void escribir_memoria_fisica(uint32_t direccion, void* valor, uint32_t tamanio) {
    memcpy(memoria_usuario + direccion, valor, tamanio);
}

void* leer_memoria_fisica(uint32_t direccion){
    return memoria_usuario + direccion;
}

void* obtener_pagina_por_marco(int marco){
    uint32_t direccion_fisica = traducir_a_direccion_fisica(marco,0);
    return leer_memoria_fisica(direccion_fisica);
}

void actualizar_pagina(uint32_t direccion_fisica,void* contenido){
    escribir_memoria_fisica(direccion_fisica,contenido,TAM_PAGINA);
}

void memoria_write(uint32_t direccion_fisica, char* texto) {
    uint32_t longitud = strlen(texto); // no incluyo el '\0'
    if(direccion_fisica%TAM_PAGINA + longitud > TAM_PAGINA){
        log_warning(memoria_log,"La solicitud de escritura excede a la pagina");
    }
    escribir_memoria_fisica(direccion_fisica, texto, longitud);
}

char* memoria_read(uint32_t direccion_fisica, uint32_t tamanio) {
    char* buffer = malloc(tamanio + 1);
    char* contenido = (char*) leer_memoria_fisica(direccion_fisica);
    memcpy(buffer,contenido,tamanio);
    buffer[tamanio] = '\0'; // aseguramos terminación
    return buffer;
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







