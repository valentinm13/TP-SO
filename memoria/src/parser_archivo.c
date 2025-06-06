#include "../headers/parser_archivo.h"

char* crear_path_completo_archivo(char* nombre_archivo){
    char* path_completo = string_new();
    string_append(&path_completo, PATH_INSTRUCCIONES);
    if (!string_ends_with(PATH_INSTRUCCIONES, "/"))
        string_append(&path_completo, "/");
    string_append(&path_completo, nombre_archivo);
    return path_completo;
}

t_list* parsear_instrucciones(char* nombre_archivo) {
    char* path_archivo = crear_path_completo_archivo(nombre_archivo);
    FILE* archivo = fopen(path_archivo, "r");
    if (!archivo) {
        log_error(memoria_log, "No se pudo abrir el archivo: %s", path_archivo);
        return NULL;
    }

    t_list* instrucciones = list_create();
    char* linea = NULL;
    size_t len = 0;

    while (getline(&linea, &len, archivo) != -1) {
        string_trim(&linea);
        if (strlen(linea) == 0) continue;

        t_instruccion* instruccion = parsear_linea(linea);
        if (instruccion)
            list_add(instrucciones, instruccion);
    }

    free(linea);
    free(path_archivo);
    fclose(archivo);
    return instrucciones;
}

t_instruccion* parsear_linea(char* linea_original) {
    char* linea = strdup(linea_original);
    string_trim(&linea);  // <- ¡fundamental!
    char** partes = string_split(linea, " ");
    if (!partes || !partes[0]) {
        string_iterate_lines(partes,(void*)free);
        free(partes);
        return NULL;
    }

    t_instruccion* instruccion = malloc(sizeof(t_instruccion));
    instruccion->codigo = strdup(partes[0]);

    // Contamos cuántos parámetros hay
    int cantidad_parametros = 0;
    while (partes[cantidad_parametros + 1]) cantidad_parametros++;

    // Copiamos los parámetros
    instruccion->parametros = malloc(sizeof(char*) * (cantidad_parametros + 1));
    for (int i = 0; i < cantidad_parametros; i++) {
        instruccion->parametros[i] = strdup(partes[i + 1]);
    }
    instruccion->parametros[cantidad_parametros] = NULL;

    string_iterate_lines(partes, (void*)free);
    free(partes);
    return instruccion;
}

void destruir_instruccion(t_instruccion* instruccion) {
    if (!instruccion) return;
    free(instruccion->codigo);
    for (int i = 0; instruccion->parametros[i] != NULL; i++) {
        free(instruccion->parametros[i]);
    }
    free(instruccion->parametros);
    free(instruccion);
}

void destruir_lista_instrucciones(t_list* instrucciones) {
    list_destroy_and_destroy_elements(instrucciones, (void*)destruir_instruccion);
}

