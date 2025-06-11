#include "../headers/inicializar_estructuras_memoria.h"

void inicializar_estructuras_memoria(){
    procesos_en_memoria = list_create();
    inicializar_memoria_usuario(TAM_MEMORIA,TAM_PAGINA);
}


void inicializar_memoria_usuario(uint32_t tam_memoria, uint32_t tam_pagina) {
    cantidad_marcos = tam_memoria / tam_pagina;
    marcos_disponibles = cantidad_marcos;

    memoria_usuario = malloc(tam_memoria);
    if (!memoria_usuario) {
        perror("Error al reservar memoria de usuario");
        exit(EXIT_FAILURE);
    }

    int bytes_bitmap = (cantidad_marcos + 7) / 8;
    bitmap_raw = calloc(bytes_bitmap, sizeof(char));
    bitarray_marcos = bitarray_create_with_mode(bitmap_raw, bytes_bitmap, LSB_FIRST);
}
