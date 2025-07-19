#include "../headers/memoria_usuario.h"


void crear_proceso_en_memoria(uint32_t pid, uint32_t tamanio, char* nombre_archivo){
    t_proceso* proceso = crear_proceso(pid, tamanio);
    proceso->instrucciones = parsear_instrucciones(nombre_archivo);
    agregar_proceso(proceso);

    if(tamanio > 0){
        int* marcos = reservar_marcos_para_proceso(proceso);
        asignar_tablas_para_proceso(proceso, marcos);
        loggear_tablas(proceso->tabla_raiz,1,0);
        free(marcos);
    }
}

void eliminar_proceso_memoria(t_proceso* proceso){
    if(proceso!= NULL){
        liberar_instrucciones(proceso);
        liberar_memoria_proceso(proceso);
        liberar_paginas_en_swap(proceso);
        free(proceso->metricas);
        pthread_mutex_lock(&mutex_procesos_en_memoria);
        list_remove_element(procesos_en_memoria, proceso);
        pthread_mutex_unlock(&mutex_procesos_en_memoria);
        free(proceso);
    }
}

void escribir_memoria_fisica(uint32_t direccion, void* valor, uint32_t tamanio) {
    pthread_mutex_lock(&mutex_memoria_usuario);
    memcpy(memoria_usuario + direccion, valor, tamanio);
    pthread_mutex_unlock(&mutex_memoria_usuario);
}

void* leer_memoria_fisica(uint32_t direccion){
    pthread_mutex_lock(&mutex_memoria_usuario);
    void* contenido = memoria_usuario + direccion;
    pthread_mutex_unlock(&mutex_memoria_usuario);
    return contenido;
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

