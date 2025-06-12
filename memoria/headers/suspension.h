#if !defined(SUSPENSION_H)
#define SUSPENSION_H

#include "memoria_usuario.h"
void realizar_suspension_proceso(uint32_t pid,int fd);
void realizar_des_suspension_proceso(uint32_t pid,int fd);
void suspender_proceso(t_proceso* proceso);
void des_suspender_proceso(t_proceso* proceso);

#endif // SUSPENSION_H
