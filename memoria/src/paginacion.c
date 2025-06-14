#include "../headers/paginacion.h"

t_tabla_paginas** construir_tablas_nivel(int nivel_actual,int* cantidad_tablas_out,int paginas_a_mapear,int* marcos,int* pagina_actual) {
    if (nivel_actual == CANTIDAD_NIVELES) {
        int cantidad_tablas = (paginas_a_mapear + ENTRADAS_POR_TABLA - 1) / ENTRADAS_POR_TABLA;
        t_tabla_paginas** hojas = malloc(sizeof(t_tabla_paginas*) * cantidad_tablas);

        for (int i = 0; i < cantidad_tablas; i++) {
            hojas[i] = malloc(sizeof(t_tabla_paginas));
            hojas[i]->entradas = calloc(ENTRADAS_POR_TABLA, sizeof(t_entrada_pagina*));

            for (int j = 0; j < ENTRADAS_POR_TABLA && *pagina_actual < paginas_a_mapear; j++) {
                hojas[i]->entradas[j] = malloc(sizeof(t_entrada_pagina));
                hojas[i]->entradas[j]->siguiente_nivel = NULL;
                hojas[i]->entradas[j]->marco_fisico = marcos[*pagina_actual];  // 👈 asignar marco
                (*pagina_actual)++;
            }
        }

        *cantidad_tablas_out = cantidad_tablas;
        return hojas;
    } else {
        int cantidad_subtablas;
        t_tabla_paginas** subtablas = construir_tablas_nivel(nivel_actual + 1,&cantidad_subtablas,paginas_a_mapear,marcos,pagina_actual);

        int cantidad_tablas_actual = (cantidad_subtablas + ENTRADAS_POR_TABLA - 1) / ENTRADAS_POR_TABLA;
        t_tabla_paginas** tablas_actual = malloc(sizeof(t_tabla_paginas*) * cantidad_tablas_actual);
        int subtabla_usada = 0;

        for (int i = 0; i < cantidad_tablas_actual; i++) {
            tablas_actual[i] = malloc(sizeof(t_tabla_paginas));
            tablas_actual[i]->entradas = calloc(ENTRADAS_POR_TABLA, sizeof(t_entrada_pagina*));

            for (int j = 0; j < ENTRADAS_POR_TABLA && subtabla_usada < cantidad_subtablas; j++) {
                tablas_actual[i]->entradas[j] = malloc(sizeof(t_entrada_pagina));
                tablas_actual[i]->entradas[j]->siguiente_nivel = subtablas[subtabla_usada++];
                tablas_actual[i]->entradas[j]->marco_fisico = -1;
            }
        }

        free(subtablas); // solo el array
        *cantidad_tablas_out = cantidad_tablas_actual;
        return tablas_actual;
    }
}

void asignar_tablas_para_proceso(t_proceso* proceso, int* marcos) {
    int paginas_a_mapear = calcular_cantidad_de_paginas(proceso->tamanio);
    int cantidad_final;
    int pagina_actual = 0;

    t_tabla_paginas** raiz_array = construir_tablas_nivel(1, &cantidad_final,paginas_a_mapear, marcos, &pagina_actual);

    proceso->tabla_raiz = raiz_array[0];
    free(raiz_array);  // solo el array de punteros
}

void loggear_tablas(t_tabla_paginas* tabla, int nivel_actual, int indent) {
    if (!tabla) return;

    for (int i = 0; i < ENTRADAS_POR_TABLA; i++) {
        t_entrada_pagina* entrada = tabla->entradas[i];
        if (entrada == NULL) continue;

        for (int j = 0; j < indent; j++) printf("  "); // indentación

        printf("Nivel %d - Entrada %d: ", nivel_actual, i);

        if (nivel_actual == CANTIDAD_NIVELES) {
            printf("→ Marco físico: %d\n", entrada->marco_fisico);
        } else if (entrada->siguiente_nivel) {
            printf("→ Subtabla\n");
            loggear_tablas(entrada->siguiente_nivel, nivel_actual + 1, indent + 1);
        } else {
            printf("→ (entrada vacía)\n");
        }
    }
}

// Destruir tablas y liberar marcos 


void liberar_tablas_recursivo(t_tabla_paginas* tabla, int nivel_actual) {
    if (!tabla) return;

    for (int i = 0; i < ENTRADAS_POR_TABLA; i++) {
        t_entrada_pagina* entrada = tabla->entradas[i];
        if (!entrada) continue;

        if (nivel_actual < CANTIDAD_NIVELES && entrada->siguiente_nivel != NULL) {
            liberar_tablas_recursivo(entrada->siguiente_nivel, nivel_actual + 1);
        }

        free(entrada);
    }

    free(tabla->entradas);
    free(tabla);
}



void liberar_marcos_desde_tablas(t_tabla_paginas* tabla, int nivel_actual) {
    if (!tabla) return;

    for (int i = 0; i < ENTRADAS_POR_TABLA; i++) {
        t_entrada_pagina* entrada = tabla->entradas[i];
        if (!entrada) continue;

        if (nivel_actual == CANTIDAD_NIVELES && entrada->marco_fisico != -1) {
            liberar_marco(entrada->marco_fisico);
            entrada->marco_fisico = -1;// La seteo en -1
            marcos_disponibles++;
        } else if (entrada->siguiente_nivel != NULL) {
            liberar_marcos_desde_tablas(entrada->siguiente_nivel, nivel_actual + 1);
        }
    }
}

void liberar_memoria_proceso(t_proceso* proceso) {
    if (!proceso || !proceso->tabla_raiz) return;

    liberar_marcos_desde_tablas(proceso->tabla_raiz, 1);
    liberar_tablas_recursivo(proceso->tabla_raiz, 1);
    proceso->tabla_raiz = NULL;
}


int* obtener_marcos_de_proceso(t_proceso* proceso){
    int paginas_totales = calcular_cantidad_de_paginas(proceso->tamanio);
    int* marcos = malloc(paginas_totales);
    int pagina = 0;
    buscar_todos_los_marcos(proceso->tabla_raiz,1,marcos,&pagina);
    return marcos;
}


void buscar_todos_los_marcos(t_tabla_paginas* tabla, int nivel_actual, int* marcos,int* pagina_actual) {
    if (!tabla) return;

    for (int i = 0; i < ENTRADAS_POR_TABLA; i++) {
        t_entrada_pagina* entrada = tabla->entradas[i];
        if (!entrada) continue;

        if (nivel_actual == CANTIDAD_NIVELES && entrada->marco_fisico != -1) {
            marcos[*pagina_actual] = entrada->marco_fisico;
            (*pagina_actual)++;  
        } else if (entrada->siguiente_nivel != NULL) {
            buscar_todos_los_marcos(entrada->siguiente_nivel, nivel_actual + 1,marcos,pagina_actual);
        }
    }
}

void actualizar_tabla_completa(t_tabla_paginas* tabla_raiz, int* marcos, int paginas_totales) {
    for (int i = 0; i < paginas_totales; i++) {
        t_entrada_pagina* entrada = obtener_entrada_final(tabla_raiz, i);
        if (entrada == NULL) {
            log_error(memoria_log, "No se pudo obtener la entrada final para la página %d", i);
            continue;
        }

        entrada->marco_fisico = marcos[i];
    }
}

t_entrada_pagina* obtener_entrada_final(t_tabla_paginas* raiz, int pagina_logica) {
    t_tabla_paginas* actual = raiz;

    for (int nivel = 0; nivel < CANTIDAD_NIVELES - 1; nivel++) {
        int indice = (pagina_logica / (int)pow(ENTRADAS_POR_TABLA, CANTIDAD_NIVELES - 1 - nivel)) % ENTRADAS_POR_TABLA;
        t_entrada_pagina* entrada = actual->entradas[indice];

        if (!entrada || !entrada->siguiente_nivel) return NULL;

        actual = entrada->siguiente_nivel;
    }

    int indice_final = pagina_logica % ENTRADAS_POR_TABLA;
    return actual->entradas[indice_final];
}

void ejecutar_obtencion_de_marco(uint32_t pid,uint32_t* entradas_por_nivel,int fd){
    t_proceso* proceso = buscar_proceso(pid);
    if(proceso != NULL){
        int marco = obtener_marco_desde_entradas(proceso->tabla_raiz,entradas_por_nivel);
        enviar_marco(marco,fd);
    }
}

int obtener_marco_desde_entradas(t_tabla_paginas* tabla_raiz, uint32_t* entradas_por_nivel) {
    t_tabla_paginas* actual = tabla_raiz;

    for (int nivel = 1; nivel <= CANTIDAD_NIVELES; nivel++) {
        uint32_t entranda_actual = entradas_por_nivel[nivel-1];

        if (entranda_actual >= ENTRADAS_POR_TABLA) {
            log_error(memoria_log, "Entrada %d fuera de rango en nivel %d", entranda_actual, nivel);
            return -1;
        }

        t_entrada_pagina* entrada = actual->entradas[entranda_actual];
        if (!entrada) {
            log_error(memoria_log, "Entrada nula en nivel %d, índice %d", nivel, entranda_actual);
            return -1;
        }

        // Si es la última entrada (nivel hoja)
        if (nivel == CANTIDAD_NIVELES) {
            if (entrada->marco_fisico == -1) {
                log_error(memoria_log, "Página no presente o marco inválido");
                return -1;
            }
            return entrada->marco_fisico;
        }
        actual = entrada->siguiente_nivel;
    }

    // No debería llegar acá
    log_error(memoria_log, "Recorrido de tabla incompleto");
    return -1;
}
