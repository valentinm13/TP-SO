#include "../headers/memoria_funciones.h"

t_proceso* crear_proceso(uint32_t pid, uint32_t tamanio,char* nombre_archivo,t_tabla_marcos* tabla_marcos){
    t_proceso* proceso = malloc(sizeof(t_proceso));
    proceso->pid = pid;
    proceso->tamanio = tamanio;
    proceso->instrucciones = parsear_instrucciones(nombre_archivo);
    proceso->tabla_marcos = tabla_marcos;
    return proceso;
}

void agregar_proceso(uint32_t pid, uint32_t tamanio,char* nombre_archivo,t_tabla_marcos* tabla_marcos){
    t_proceso* proceso = crear_proceso(pid,tamanio,nombre_archivo,tabla_marcos);
    list_add(procesos_en_memoria,proceso);
}

t_proceso* buscar_proceso(uint32_t pid){
    bool encontrar_pid(void* ptr){
        t_proceso* proceso = (t_proceso*) ptr;
        return proceso->pid == pid;
    }
    return list_find(procesos_en_memoria,encontrar_pid);
}

void log_marcos_proceso(uint32_t pid) {
    t_proceso* proceso = buscar_proceso(pid);
    if(proceso != NULL){
        t_tabla_marcos* tabla = proceso->tabla_marcos;
        char* mensaje = string_new();
        string_append_with_format(&mensaje, "PID %d tiene asignados los marcos: ", pid);
        for (int j = 0; j < tabla->cantidad_paginas; j++) {
            string_append_with_format(&mensaje, "%d", tabla->marcos_asignados[j]);
            if (j < tabla->cantidad_paginas - 1) {
                string_append(&mensaje, ", ");
            }
        }
        log_info(memoria_log, "%s", mensaje);
        free(mensaje);
    }
    else{
        log_warning(memoria_log, "No se encontró un proceso con PID %d", pid);
    }
}