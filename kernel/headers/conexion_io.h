#if !defined(CONEXION_IO)
#define CONEXION_IO

#include "syscalls.h"
#include "utils/headers/kernel-memoria.h"


void iniciar_conexion_io();
void* manejar_cliente_io(void* arg);
void atender_io(t_io* io);

bool verificar_finalizacion_io(uint32_t pid,t_io* io);
void finalizar_uso_io(t_io* io);
void buscar_proceso_bloqueado(t_io* io);
void desconectar_io(t_io* io);
void finalizar_proceso_en_io(t_io* io);
void finalizar_procesos_bloqueados_por_io(t_io* io);

#endif // CONEXION_IO
