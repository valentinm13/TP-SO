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
    
    log_info(memoria_log, "Cargando en memoria pid %d, tamanio %d, archivo %s", pid, tamanio, archivo);
    list_add(MEMORIA_MOCK, p);
}

void sacar_de_memoria(int pid) {
    bool _match_pid(void* elem) {
        t_proceso* p = (t_proceso*) elem;
        return p->pid == pid;
    }
    
    t_proceso* p = list_find(MEMORIA_MOCK, _match_pid);
    // free(p->archivo);
    free(p);
}