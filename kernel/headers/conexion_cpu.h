#if !defined(CONEXION_CPU)
#define CONEXION_CPU

#include "syscalls.h"
#include "utils/headers/kernel-memoria.h"

void iniciar_conexion_cpu();
void* manejar_cliente_cpu_dispatch(void* arg);
void atender_cpu_dispatch(t_cpu* cpu);

void* manejar_cliente_cpu_interrupt(void* arg);
void atender_cpu_interrupt(t_cpu* cpu);


#endif // CONEXION_CPU
