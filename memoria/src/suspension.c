#include "../headers/suspension.h"

void ejecutar_suspension_proceso(uint32_t pid,int fd){
    t_proceso* proceso = buscar_proceso(pid);
    if (proceso == NULL) {
        log_error(memoria_log, "No se encontró el proceso con PID %d", pid);
        return;
    }
    suspender_proceso(proceso);
    enviar_respuesta_ok(fd);
}

void ejecutar_des_suspension_proceso(uint32_t pid,int fd){
    t_proceso* proceso = buscar_proceso(pid);
    if (proceso == NULL) {
        log_error(memoria_log, "No se encontró el proceso con PID %d", pid);
        return;
    }
    des_suspender_proceso(proceso);
    enviar_respuesta_ok(fd);
}


void suspender_proceso(t_proceso* proceso) {
    int paginas = calcular_cantidad_de_paginas(proceso->tamanio);
    int* marcos = obtener_marcos_de_proceso(proceso);
    liberar_marcos_desde_tablas(proceso->tabla_raiz,1);

    FILE* swap_file = fopen(PATH_SWAPFILE, "r+b");
    if (!swap_file) {
        log_error(memoria_log, "No se pudo abrir el archivo de SWAP.");
        free(marcos);
        return;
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
    free(marcos);
    log_info(memoria_log, "Proceso %d suspendido. Páginas guardadas en SWAP.", proceso->pid);
}

void des_suspender_proceso(t_proceso* proceso) {
    int paginas = calcular_cantidad_de_paginas(proceso->tamanio);
    int* nuevos_marcos = reservar_marcos_para_proceso(proceso);
    actualizar_tabla_completa(proceso->tabla_raiz,nuevos_marcos,paginas);
   
    FILE* swap_file = fopen(PATH_SWAPFILE, "r+b");
    if (!swap_file) {
        log_error(memoria_log, "No se pudo abrir el archivo de SWAP para lectura.");
        free(nuevos_marcos);
        return;
    }

    for (int i = 0; i < paginas; i++) {
        t_pagina_en_swap* pagina_en_swap = list_get(proceso->paginas_en_swap, i);

        // Reservamos un buffer para leer la página desde swap
        void* buffer = malloc(TAM_PAGINA);
        fseek(swap_file, pagina_en_swap->offset_en_swap, SEEK_SET);
        fread(buffer, TAM_PAGINA, 1, swap_file);

        // Escribimos el contenido en la dirección física del marco nuevo
        uint32_t direccion_fisica = traducir_a_direccion_fisica(nuevos_marcos[i], 0);
        actualizar_pagina(direccion_fisica,buffer);

        free(buffer);
        free(pagina_en_swap);
    }

    fclose(swap_file);
    list_clean(proceso->paginas_en_swap);  // vacía la lista pero no la destruye
    free(nuevos_marcos);
    loggear_tablas(proceso->tabla_raiz,1,0);
    log_info(memoria_log, "Proceso %d restaurado desde SWAP.", proceso->pid);
}
