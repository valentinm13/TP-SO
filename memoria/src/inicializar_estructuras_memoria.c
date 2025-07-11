#include "../headers/inicializar_estructuras_memoria.h"

void inicializar_estructuras_memoria(){
    memoria_max_por_proceso = calcular_tamanio_max_proceso();
    procesos_en_memoria = list_create();
    inicializar_memoria_usuario();
    log_debug(memoria_log,"Estructuras de memoria inicializadas");
}

uint32_t calcular_tamanio_max_proceso(){
    uint32_t memoria_proceso = pow(ENTRADAS_POR_TABLA,CANTIDAD_NIVELES)* TAM_PAGINA;
    if(memoria_proceso > TAM_MEMORIA){
        memoria_proceso = TAM_MEMORIA - (TAM_MEMORIA%TAM_PAGINA);
        return memoria_proceso;
    }
    return memoria_proceso;
}

void inicializar_memoria_usuario() {
    cantidad_marcos = TAM_MEMORIA / TAM_PAGINA;
    marcos_disponibles = cantidad_marcos;

    memoria_usuario = malloc(TAM_MEMORIA); // Podria reserva solo la cantidad necesaria para los marcos
    if (!memoria_usuario) {
        log_error(memoria_log,"Error al reservar memoria de usuario");
        exit(EXIT_FAILURE);
    }

    int bytes_bitmap = (cantidad_marcos + 7) / 8;
    bitmap_raw = calloc(bytes_bitmap, sizeof(char));
    bitarray_marcos = bitarray_create_with_mode(bitmap_raw, bytes_bitmap, LSB_FIRST);

}
