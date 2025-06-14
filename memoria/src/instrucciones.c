#include "../headers/instrucciones.h"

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
        perror("Error abriendo archivo de instrucciones");
        return NULL;
    }

    t_list* instrucciones = list_create();
    char* linea = NULL;
    size_t len = 0;

    while (getline(&linea, &len, archivo) != -1) {
        // Copiamos la línea porque string_trim() puede reallocar
        char* linea_copia = strdup(linea);
        string_trim(&linea_copia);

        if (strlen(linea_copia) == 0) {
            free(linea_copia);
            continue;
        }

        t_instruccion* instruccion = parsear_linea(linea_copia);
        if (instruccion){
            list_add(instrucciones, instruccion);
            free(linea_copia);
        }
    }
    free(linea);
    free(path_archivo);
    fclose(archivo);
    return instrucciones;
}


t_instruccion* parsear_linea(char* linea) {
    char** partes = string_split(linea, " ");
    if (!partes || !partes[0]) {
        string_array_destroy(partes);
        return NULL;
    }

    t_instruccion* instruccion = malloc(sizeof(t_instruccion));
    instruccion->codigo = strdup(partes[0]);

    // Contar parámetros
    int cantidad_parametros = 0;
    while (partes[cantidad_parametros + 1] != NULL)
        cantidad_parametros++;

    if (cantidad_parametros > 0) {
        instruccion->parametros = malloc(sizeof(char*) * (cantidad_parametros + 1));
        for (int i = 0; i < cantidad_parametros; i++) {
            instruccion->parametros[i] = strdup(partes[i + 1]);
        }
        instruccion->parametros[cantidad_parametros] = NULL;
    } else {
        instruccion->parametros = NULL;
    }

    string_array_destroy(partes);
    return instruccion;
}


void mostrar_instrucciones(t_list* instrucciones){
    for (int i = 0; i < list_size(instrucciones); i++) {
        t_instruccion* inst = list_get(instrucciones, i);
        printf("Instrucción: %s\n", inst->codigo);
        if(inst->parametros){
            for (int j = 0; inst->parametros[j] != NULL; j++) {
            printf("  Param %d: %s\n", j, inst->parametros[j]);
            }
        }
    }
}

void destruir_instruccion(void* instr_ptr) {
    t_instruccion* instruccion = (t_instruccion*) instr_ptr;

    free(instruccion->codigo);

    if (instruccion->parametros) {
        for (int i = 0; instruccion->parametros[i] != NULL; i++) {
            free(instruccion->parametros[i]);
        }
        free(instruccion->parametros);
    }

    free(instruccion);
}

void liberar_instrucciones(t_proceso* proceso) {
    if (proceso->instrucciones) {
        list_destroy_and_destroy_elements(proceso->instrucciones, destruir_instruccion);
        proceso->instrucciones = NULL;
    }
}

t_instruccion* obtener_instruccion(uint32_t pid, uint32_t pc){
    t_proceso* proceso = buscar_proceso(pid);
    if(proceso != NULL){
        t_instruccion* instruccion = list_get(proceso->instrucciones,pc);
        return instruccion;
    }
    return NULL;
}

void ejecutar_solicitud_instruccion(uint32_t pid, uint32_t pc, int fd){
    t_instruccion* instruccion = obtener_instruccion(pid,pc);
    if(instruccion != NULL){
        enviar_instruccion(instruccion->codigo,instruccion->parametros,fd);
    }
}


