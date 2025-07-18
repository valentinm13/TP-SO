#if !defined(SWAP_H)
#define SWAP_H

#include "memoria_usuario.h"

void suspender_proceso(t_proceso* proceso);
void des_suspender_proceso(t_proceso* proceso);

/**************************** SWAP ADMINISTRADO ******************************/

void suspender_proceso_administrado(t_proceso* proceso);
void des_suspender_proceso_administrado(t_proceso* proceso);
#endif // SUSPENSION_H
