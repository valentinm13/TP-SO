#include "../headers/memoria_funciones.h"

t_proceso *crear_proceso(uint32_t pid, uint32_t tamanio)
{
    t_proceso *proceso = malloc(sizeof(t_proceso));
    proceso->pid = pid;
    proceso->tamanio = tamanio;
    proceso->instrucciones = NULL;
    proceso->tabla_raiz = NULL;
    proceso->paginas_en_swap = list_create();
    proceso->metricas = calloc(1, sizeof(t_metricas_proceso)); // Iniacializo todos sus valores en 0    
    return proceso;
}

void agregar_proceso(t_proceso *proceso)
{
    pthread_mutex_lock(&mutex_procesos_en_memoria);
    list_add(procesos_en_memoria, proceso);
    pthread_mutex_unlock(&mutex_procesos_en_memoria);
}

t_proceso *buscar_proceso(uint32_t pid)
{
    bool encontrar_pid(void *ptr)
    {
        t_proceso *proceso = (t_proceso *)ptr;
        return proceso->pid == pid;
    }

    pthread_mutex_lock(&mutex_procesos_en_memoria);
    t_proceso* proceso = list_find(procesos_en_memoria, encontrar_pid);
    pthread_mutex_unlock(&mutex_procesos_en_memoria);

    return proceso;
}

int calcular_cantidad_de_paginas(int tamanio)
{
    if(tamanio == 0) return 0;
    if(tamanio < TAM_PAGINA) return 1;
    
    return (tamanio + TAM_PAGINA - 1) / TAM_PAGINA;
}

bool hay_memoria_suficiente(uint32_t tamanio)
{
    if(tamanio == 0) return true;

    int paginas_necesarias = calcular_cantidad_de_paginas(tamanio);

    bool resultado = paginas_necesarias <= marcos_disponibles;

    return resultado;
}

int *reservar_marcos_para_proceso(t_proceso *proceso)
{
    if (proceso->tamanio == 0) return NULL;

    uint32_t tamanio = proceso->tamanio;
    int paginas_necesarias = (tamanio + TAM_PAGINA - 1) / TAM_PAGINA;

    int* marcos = malloc(sizeof(int) * paginas_necesarias);
    if (!marcos) return NULL;

    int asignados = 0;

    for (int i = 0; i < cantidad_marcos && asignados < paginas_necesarias; i++) {
        if (!esta_ocupado(i)) {
            ocupar_marco(i);
            marcos[asignados++] = i;
        }
    }

    if (asignados < paginas_necesarias) {
        // No se pudieron asignar todos los marcos: liberar los que se reservaron
        for (int j = 0; j < asignados; j++) {
            liberar_marco(marcos[j]);
        }
        free(marcos);
        return NULL;
    }



    marcos_disponibles -= paginas_necesarias;

    return marcos;
}


void ocupar_marco(int marco)
{
    bitarray_set_bit(bitarray_marcos, marco);
}

void liberar_marco(int marco)
{
    bitarray_clean_bit(bitarray_marcos, marco);
}

bool esta_ocupado(int marco)
{
    return bitarray_test_bit(bitarray_marcos, marco);
}

void liberar_memoria(){
    free(memoria_usuario);
    bitarray_destroy(bitarray_marcos);
    free(bitmap_raw);
}

uint32_t traducir_a_direccion_fisica(int marco, uint32_t desplazamiento)
{
    return marco * TAM_PAGINA + desplazamiento;
}

uint32_t calcular_offset_libre() {
    uint32_t offset = offset_swap_actual;
    offset_swap_actual += TAM_PAGINA;
    return offset;
}

t_pagina_en_swap* crear_pagina_en_swap(uint32_t pagina, uint32_t offset){
    t_pagina_en_swap* pagina_en_swap = malloc(sizeof(t_pagina_en_swap));
    pagina_en_swap->pagina = pagina;
    pagina_en_swap->offset_en_swap = offset;
    return pagina_en_swap;
}

void liberar_paginas_en_swap(t_proceso* proceso) {
    if (proceso->paginas_en_swap == NULL) return;
    pthread_mutex_lock(&mutex_swap);
    if (!list_is_empty(proceso->paginas_en_swap)) {
        void liberar_entrada(void* elemento) {
            t_pagina_en_swap* pagina = (t_pagina_en_swap*)elemento;
            int pagina_swap = pagina->offset_en_swap / TAM_PAGINA;
            bitarray_clean_bit(bitmap_swap, pagina_swap);
            free(pagina);
        }
        list_destroy_and_destroy_elements(proceso->paginas_en_swap, liberar_entrada);
    } else {
        list_destroy(proceso->paginas_en_swap);
    }
    pthread_mutex_unlock(&mutex_swap);
    proceso->paginas_en_swap = NULL;
}

void loguear_metricas_proceso(t_proceso* proceso) {
    t_metricas_proceso* m = proceso->metricas;
    log_info(memoria_log,
        "## PID: <%d> - Proceso Destruido - Métricas - Acc.T.Pag: <%d>; Inst.Sol.: <%d>; SWAP: <%d>; Mem.Prin.: <%d>; Lec.Mem.: <%d>; Esc.Mem.: <%d>",
        proceso->pid,
        m->accesos_tablas,
        m->instrucciones_solicitadas,
        m->bajadas_a_swap,
        m->subidas_a_memoria,
        m->lecturas,
        m->escrituras
    );
}
