#include "../headers/memoria_mock.h"

int memoria_disponible() {
    int result = MAX_MEMORIA_MOCK - memoria_en_uso();
    // log_info(memoria_log, "Memoria disponible %d", result);
    return result;
}

int memoria_en_uso() {
    if(list_is_empty(MEMORIA_MOCK))
        return 0;
    
    int result = 0;
    void sumar_tamanio(void* p){
        t_proceso* proceso = (t_proceso*) p;
        result += proceso->tamanio;
    }

    list_iterate(MEMORIA_MOCK, sumar_tamanio);
    // log_info(memoria_log, "Memoria en uso %d", result);
    return result;
}

void cargar_en_memoria(int pid, int tamanio, char* archivo) {
    t_proceso* p = malloc(sizeof(t_proceso));
    p->pid = pid;
    p->tamanio = tamanio;
    p->archivo = archivo;
    
    list_add(MEMORIA_MOCK, p);
    log_info(memoria_log, "PID %d cargado en memoria. Memoria en uso %d, memoria disponible %d", pid, memoria_en_uso(), memoria_disponible());
}

void sacar_de_memoria(int pid) {
    bool _match_pid(void* elem) {
        t_proceso* p = (t_proceso*) elem;
        return p->pid == pid;
    }

    void destroy(void* elem) {
        free(elem);
    }
    
    list_remove_and_destroy_by_condition(MEMORIA_MOCK, _match_pid, destroy);
    log_info(memoria_log, "PID %d eliminado de memoria. Memoria en uso %d, memoria disponible %d", pid, memoria_en_uso(), memoria_disponible());
}