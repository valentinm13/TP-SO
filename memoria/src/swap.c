#include "../headers/swap.h"

void suspender_proceso(t_proceso* proceso) {
    if(proceso->tamanio == 0) return;

    int paginas = calcular_cantidad_de_paginas(proceso->tamanio);
    int* marcos = obtener_marcos_de_proceso(proceso);

    pthread_mutex_lock(&mutex_swap);

    FILE* swap_file = fopen(PATH_SWAPFILE, "r+b");
    if (!swap_file) {
        swap_file = fopen(PATH_SWAPFILE, "w+b");
        if (!swap_file) {
            log_error(memoria_log, "No se pudo crear el archivo de SWAP.");
            pthread_mutex_unlock(&mutex_swap);
            free(marcos);
            return;
        } else {
            log_info(memoria_log, "Archivo de SWAP creado: %s", PATH_SWAPFILE);
        }
    }

    for (int i = 0; i < paginas; i++) {
        void* origen = obtener_pagina_por_marco(marcos[i]);
        uint32_t offset = calcular_offset_libre();

        fseek(swap_file, offset, SEEK_SET);
        fwrite(origen, TAM_PAGINA, 1, swap_file);

        t_pagina_en_swap* pagina_en_swap = crear_pagina_en_swap(i,offset);
        list_add(proceso->paginas_en_swap, pagina_en_swap);

    }
    fclose(swap_file);

    pthread_mutex_unlock(&mutex_swap);

    pthread_mutex_lock(&mutex_memoria_disponible);
    liberar_marcos_desde_tablas(proceso->tabla_raiz, 1);
    pthread_mutex_unlock(&mutex_memoria_disponible);
    
    free(marcos);
    log_info(memoria_log, "Proceso %d suspendido. Paginas guardadas en SWAP.", proceso->pid);
}


void des_suspender_proceso(t_proceso* proceso) {
    if(proceso->tamanio == 0) return;
    
    int paginas = calcular_cantidad_de_paginas(proceso->tamanio);
    int* nuevos_marcos = reservar_marcos_para_proceso(proceso);
    actualizar_tabla_completa(proceso->tabla_raiz,nuevos_marcos,paginas);

    pthread_mutex_lock(&mutex_swap);
   
    FILE* swap_file = fopen(PATH_SWAPFILE, "r+b");
    if (!swap_file) {
        log_error(memoria_log, "No se pudo abrir el archivo de SWAP para lectura.");
        pthread_mutex_unlock(&mutex_swap);
        free(nuevos_marcos);
        return;
    }

    for (int i = 0; i < paginas; i++) {
        t_pagina_en_swap* pagina_en_swap = list_get(proceso->paginas_en_swap, i);

        // Reservamos un buffer para leer la página desde swap
        void* buffer = malloc(TAM_PAGINA);
        fseek(swap_file, pagina_en_swap->offset_en_swap, SEEK_SET);
        size_t leidos = fread(buffer, TAM_PAGINA, 1, swap_file);
            if (leidos != 1) {
            log_error(memoria_log, "Error al leer página %d desde SWAP.", i);
            free(buffer);
            free(nuevos_marcos);
            fclose(swap_file);
            pthread_mutex_unlock(&mutex_swap);
            return;
        }

        // Escribimos el contenido en la dirección física del marco nuevo
        uint32_t direccion_fisica = traducir_a_direccion_fisica(nuevos_marcos[i], 0);
        actualizar_pagina(direccion_fisica,buffer);

        free(buffer);
        free(pagina_en_swap);
    }

    fclose(swap_file);
    pthread_mutex_unlock(&mutex_swap);
    list_clean(proceso->paginas_en_swap);  // vacía la lista pero no la destruye
    free(nuevos_marcos);
    loggear_tablas(proceso->tabla_raiz,1,0);
    log_info(memoria_log, "Proceso %d restaurado desde SWAP.", proceso->pid);
}

/**************************** SWAP ADMINISTRADO ******************************/

void suspender_proceso_administrado(t_proceso* proceso) {
    if (proceso->tamanio == 0) return;

    int paginas = calcular_cantidad_de_paginas(proceso->tamanio);
    int* marcos = obtener_marcos_de_proceso(proceso);

    pthread_mutex_lock(&mutex_swap);

    FILE* swap_file = fopen(PATH_SWAPFILE, "r+b");
    if (!swap_file) {
        swap_file = fopen(PATH_SWAPFILE, "w+b");
        if (!swap_file) {
            log_error(memoria_log, "No se pudo abrir o crear el archivo de SWAP.");
            pthread_mutex_unlock(&mutex_swap);
            free(marcos);
            return;
        } else {
            log_info(memoria_log, "Archivo de SWAP creado: %s", PATH_SWAPFILE);
        }
    }

    for (int i = 0; i < paginas; i++) {
        void* origen = obtener_pagina_por_marco(marcos[i]);

        // Buscar página libre en el bitmap
        int pagina_swap = -1;
        for (int j = 0; j < bitarray_get_max_bit(bitmap_swap); j++) {
            if (!bitarray_test_bit(bitmap_swap, j)) {
                pagina_swap = j;
                break;
            }
        }

        // Si no hay lugar, expandimos el archivo y el bitmap
        if (pagina_swap == -1) {
            pagina_swap = bitarray_get_max_bit(bitmap_swap);
            fseek(swap_file, pagina_swap * TAM_PAGINA, SEEK_SET);
            char* vacia = calloc(1, TAM_PAGINA);
            fwrite(vacia, TAM_PAGINA, 1, swap_file);
            free(vacia);

            // Expandimos el bitmap
            int bits_actuales = bitarray_get_max_bit(bitmap_swap);
            int bits_nuevos = bits_actuales + 1;  // agregamos al menos 1 bit
            int nuevo_tam_bytes = (bits_nuevos + 7) / 8;
            int viejo_tam_bytes = bitmap_swap->size;

            if (nuevo_tam_bytes > viejo_tam_bytes) {
                char* nuevo_mapa = realloc(bitmap_swap->bitarray, nuevo_tam_bytes);
                if (!nuevo_mapa) {
                    log_error(memoria_log, "Error al expandir el bitmap del SWAP");
                    fclose(swap_file);
                    pthread_mutex_unlock(&mutex_swap);
                    free(marcos);
                    return;
                }

                memset(nuevo_mapa + viejo_tam_bytes, 0, nuevo_tam_bytes - viejo_tam_bytes);
                bitmap_swap->bitarray = nuevo_mapa;
                bitmap_swap->size = nuevo_tam_bytes;
            }

        }

        // Marcar como usada
        bitarray_set_bit(bitmap_swap, pagina_swap);

        // Escribimos en el archivo
        fseek(swap_file, pagina_swap * TAM_PAGINA, SEEK_SET);
        fwrite(origen, TAM_PAGINA, 1, swap_file);

        // Guardar en proceso
        t_pagina_en_swap* pagina_en_swap = crear_pagina_en_swap(i, pagina_swap * TAM_PAGINA);
        list_add(proceso->paginas_en_swap, pagina_en_swap);
    }

    fclose(swap_file);
    pthread_mutex_unlock(&mutex_swap);

    pthread_mutex_lock(&mutex_memoria_disponible);
    liberar_marcos_desde_tablas(proceso->tabla_raiz, 1);
    pthread_mutex_unlock(&mutex_memoria_disponible);

    free(marcos);
    log_info(memoria_log, "Proceso %d suspendido. Páginas guardadas en SWAP.", proceso->pid);
}


void des_suspender_proceso_administrado(t_proceso* proceso) {
    if (proceso->tamanio == 0) return;

    int paginas = calcular_cantidad_de_paginas(proceso->tamanio);
    int* nuevos_marcos = reservar_marcos_para_proceso(proceso);
    actualizar_tabla_completa(proceso->tabla_raiz, nuevos_marcos, paginas);

    pthread_mutex_lock(&mutex_swap);

    FILE* swap_file = fopen(PATH_SWAPFILE, "r+b");
    if (!swap_file) {
        log_error(memoria_log, "No se pudo abrir el archivo de SWAP.");
        pthread_mutex_unlock(&mutex_swap);
        free(nuevos_marcos);
        return;
    }

    for (int i = 0; i < paginas; i++) {
        t_pagina_en_swap* pagina_en_swap = list_get(proceso->paginas_en_swap, i);

        // Reservamos un buffer para leer desde SWAP
        void* buffer = malloc(TAM_PAGINA);
        fseek(swap_file, pagina_en_swap->offset_en_swap, SEEK_SET);
        size_t leidos = fread(buffer, TAM_PAGINA, 1, swap_file);
            if (leidos != 1) {
            log_error(memoria_log, "Error al leer página %d desde SWAP.", i);
            free(buffer);
            free(nuevos_marcos);
            fclose(swap_file);
            pthread_mutex_unlock(&mutex_swap);
            return;
        }

        // Escribimos en el marco asignado al proceso
        uint32_t direccion_fisica = traducir_a_direccion_fisica(nuevos_marcos[i], 0);
        escribir_memoria_fisica(direccion_fisica, buffer, TAM_PAGINA);

        // Liberamos la posición en el bitmap de swap
        int pagina_swap = pagina_en_swap->offset_en_swap / TAM_PAGINA;
        bitarray_clean_bit(bitmap_swap, pagina_swap);

        // Limpieza
        free(buffer);
        free(pagina_en_swap);
    }

    fclose(swap_file);

    pthread_mutex_unlock(&mutex_swap);

    list_clean(proceso->paginas_en_swap); // Limpia pero conserva la estructura
    free(nuevos_marcos);

    loggear_tablas(proceso->tabla_raiz, 1, 0);
    log_info(memoria_log, "Proceso %d restaurado desde SWAP.", proceso->pid);
}

