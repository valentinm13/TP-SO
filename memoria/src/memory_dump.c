#include "../headers/memory_dump.h"

void memory_dump(t_proceso* proceso) {
    if(proceso->tamanio == 0) return;

    int* marcos = obtener_marcos_de_proceso(proceso);
    int paginas_totales = calcular_cantidad_de_paginas(proceso->tamanio);

    void* buffer = malloc(paginas_totales * TAM_PAGINA);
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
    // 1. Normalizar el path
    char* path_con_slash = string_ends_with(DUMP_PATH, "/")
        ? strdup(DUMP_PATH)
        : string_from_format("%s/", DUMP_PATH);

    // 2. Verificar si el directorio existe
    struct stat st = {0};
    if (stat(path_con_slash, &st) == -1) {
        if (mkdir(path_con_slash, 0755) == -1) {
            log_error(memoria_log, "No se pudo crear el directorio %s", path_con_slash);
            free(path_con_slash);
            return;
        }
    }

    // 3. Obtener timestamp
    time_t ahora = time(NULL);
    char timestamp[32];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d-%H:%M:%S", localtime(&ahora));

    // 4. Crear nombre de archivo completo
    char* nombre_archivo = string_from_format("%s%d-%s.dmp", path_con_slash, pid, timestamp);
    free(path_con_slash);

    // 5. Abrir archivo
    FILE* archivo = fopen(nombre_archivo, "wb");
    if (archivo == NULL) {
        log_error(memoria_log, "No se pudo crear el archivo de dump: %s", nombre_archivo);
        free(nombre_archivo);
        return;
    }

    // 6. Escribir contenido
    fwrite(contenido, tamanio, 1, archivo);
    fclose(archivo);

    log_debug(memoria_log, "Memory dump generado para PID %d en %s", pid, nombre_archivo);
    free(nombre_archivo);
}
