#ifndef MEMORIA_MOCK_H
#define MEMORIA_MOCK_H

#include "memoria_gestor.h"

int memoria_disponible();
int memoria_en_uso();
void cargar_en_memoria(int pid, int tamanio, char* archivo);
void sacar_de_memoria(int pid);

#endif