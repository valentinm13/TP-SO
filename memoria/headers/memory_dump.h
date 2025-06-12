#if !defined(MEMORY_DUMP_H)
#define MEMORY_DUMP_H

#include "memoria_usuario.h"

void memory_dump(t_proceso* proceso);
void escribir_archivo_dump(uint32_t pid, void* contenido, size_t tamanio);
void realizar_memory_dump(uint32_t pid,int fd);

#endif // MEMORY_DUMP_H
