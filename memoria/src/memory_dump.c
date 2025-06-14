#include "../headers/memory_dump.h"

void ejecutar_memory_dump(uint32_t pid,int fd){
    t_proceso* proceso = buscar_proceso(pid);
    if (proceso == NULL) {
        log_error(memoria_log, "No se encontró el proceso con PID %d", pid);
        return;
    }
    memory_dump(proceso);
    enviar_respuesta_ok(fd);
}

void memory_dump(t_proceso* proceso) {
    int* marcos = obtener_marcos_de_proceso(proceso);
    int paginas_totales = calcular_cantidad_de_paginas(proceso->tamanio);

    void* buffer = malloc(proceso->tamanio);
    int offset = 0;

    for (int i = 0; i < paginas_totales; i++) {
        void* pagina = obtener_pagina_por_marco(marcos[i]);
        memcpy(buffer + offset, pagina, TAM_PAGINA);
        offset += TAM_PAGINA;
    }

    escribir_archivo_dump(proceso->pid, buffer, proceso->tamanio);

    free(buffer);
    free(marcos);
}

void escribir_archivo_dump(uint32_t pid, void* contenido, size_t tamanio) {
    // Obtener timestamp
    time_t ahora = time(NULL);
    char timestamp[32];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d-%H:%M:%S", localtime(&ahora));

    // Crear nombre de archivo
    char* nombre_archivo = string_from_format("%s<%d>-<%s>.dmp", DUMP_PATH, pid, timestamp);

    // Abrir archivo
    FILE* archivo = fopen(nombre_archivo, "wb");
    if (archivo == NULL) {
        log_error(memoria_log, "No se pudo crear el archivo de dump: %s", nombre_archivo);
        free(nombre_archivo);
        return;
    }

    // Escribir contenido
    fwrite(contenido, tamanio, 1, archivo);
    fclose(archivo);

    log_info(memoria_log, "Memory dump generado para PID %d en %s", pid, nombre_archivo);

    free(nombre_archivo);
}