#include "../headers/memoria_usuario.h"

int buscar_marco_libre() {
    for (int i = 0; i < cantidad_marcos; i++) {
        if (!bitarray_test_bit(bitarray_marcos, i)) {
            return i;
        }
    }
    return -1; // No hay marcos libres
}

void ocupar_marco(int marco) {
    bitarray_set_bit(bitarray_marcos, marco);
}

void liberar_marco(int marco) {
    bitarray_clean_bit(bitarray_marcos, marco);
}

bool esta_ocupado(int marco) {
    return bitarray_test_bit(bitarray_marcos, marco);
}

void liberar_memoria() {
    free(memoria_usuario);
    bitarray_destroy(bitarray_marcos);
    free(bitmap_raw);
}


bool reservar_memoria_proceso(uint32_t pid, uint32_t tamanio,char* nombre_archivo) {
    int paginas_necesarias = (tamanio + TAM_PAGINA - 1) / TAM_PAGINA;

    if (paginas_necesarias > marcos_disponibles) {
        return false;
    }

    int* marcos = malloc(sizeof(int) * paginas_necesarias);
    int asignados = 0;

    for (int i = 0; i < cantidad_marcos && asignados < paginas_necesarias; i++) {
        if (!bitarray_test_bit(bitarray_marcos, i)) {
            bitarray_set_bit(bitarray_marcos, i);
            marcos[asignados++] = i;
        }
    }

    if (asignados < paginas_necesarias) {
        // rollback
        for (int j = 0; j < asignados; j++)
            bitarray_clean_bit(bitarray_marcos, marcos[j]);
        free(marcos);
        return false;
    }

    marcos_disponibles -= paginas_necesarias;  // ← NUEVO
    t_tabla_marcos* tabla = malloc(sizeof(t_tabla_marcos));
    tabla->cantidad_paginas = paginas_necesarias;
    tabla->marcos_asignados = marcos;
    agregar_proceso(pid,tamanio,nombre_archivo,tabla);

    return true;
}

void liberar_memoria_proceso(uint32_t pid) {
    t_proceso* proceso = buscar_proceso(pid);
    t_tabla_marcos* tabla = proceso->tabla_marcos;
    for (int i = 0; i < tabla->cantidad_paginas; i++) {
        bitarray_clean_bit(bitarray_marcos, tabla->marcos_asignados[i]);
    }

    marcos_disponibles += tabla->cantidad_paginas;  // ← NUEVO
}