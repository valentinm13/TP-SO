#include "../headers/inicializar_estructuras_memoria.h"

void inicializar_estructuras_memoria(){
    memoria_max_por_proceso = calcular_tamanio_max_proceso();
    procesos_en_memoria = list_create();
    inicializar_memoria_usuario();
    inicializar_swap();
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

    memoria_usuario = calloc(TAM_MEMORIA, 1);
    if (!memoria_usuario) {
        log_error(memoria_log,"Error al reservar memoria de usuario");
        exit(EXIT_FAILURE);
    }

    int bytes_bitmap = (cantidad_marcos + 7) / 8;
    bitmap_raw = calloc(bytes_bitmap, sizeof(char));
    bitarray_marcos = bitarray_create_with_mode(bitmap_raw, bytes_bitmap, LSB_FIRST);

}

void inicializar_swap() {
    FILE* swap_file = fopen(PATH_SWAPFILE, "r+b");
    if (!swap_file) {
        swap_file = fopen(PATH_SWAPFILE, "w+b");
        if (!swap_file) {
            log_error(memoria_log, "No se pudo crear el archivo de SWAP.");
            return;
        }
        log_info(memoria_log, "Archivo de SWAP creado: %s", PATH_SWAPFILE);
    }

    if(string_equals_ignore_case(SWAP_ADMINISTRADO,"SI")){
        // Tamaño actual del swap
        fseek(swap_file, 0, SEEK_END);
        size_t tam_actual = ftell(swap_file);
        int paginas = tam_actual / TAM_PAGINA;

        // Bitmap inicial vacío o con páginas existentes
        size_t tam_bitarray = (paginas + 7) / 8;
        void* buffer = calloc(tam_bitarray, 1);  // todas las páginas están libres inicialmente
        bitmap_swap = bitarray_create_with_mode(buffer, tam_bitarray, LSB_FIRST);
    }
    
    fclose(swap_file);
}
