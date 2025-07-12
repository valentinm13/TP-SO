#include <utils/headers/cpu-memoria.h>

/*************** SOLICITUD INSTRUCCION ********************/

void enviar_solicitud_instruccion(uint32_t pid, uint32_t pc, int fd)
{
    t_paquete *paquete = crear_paquete(SOLICITUD_INSTRUCCION);
    buffer_add_uint32(paquete->buffer, pid);
    buffer_add_uint32(paquete->buffer, pc);
    enviar_paquete(paquete, fd);
}

solicitud_instruccion *recibir_solicitud_instruccion(int fd)
{
    t_buffer *buffer = recibir_buffer(fd);
    solicitud_instruccion *solicitud = malloc(sizeof(solicitud_instruccion));
    solicitud->pid = buffer_read_uint32(buffer);
    solicitud->pc = buffer_read_uint32(buffer);
    eliminar_buffer(buffer);
    return solicitud;
}

void enviar_instruccion(char *codigo, char **parametros, int fd)
{
    t_paquete *paquete = crear_paquete(INSTRUCCION);
    buffer_add_string(paquete->buffer, codigo);
    if (parametros != NULL)
    {
        for (int i = 0; parametros[i] != NULL; i++)
        {
            buffer_add_string(paquete->buffer, parametros[i]);
        }
    }
    enviar_paquete(paquete, fd);
}

t_buffer *recibir_instruccion(int fd)
{
    int cod_op = recibir_operacion(fd);
    if (INSTRUCCION == cod_op)
    {
        t_buffer *buffer = recibir_buffer(fd);
        return buffer;
    }

    return NULL;
}

/********************** SOLICITUD DE MARCO *********************/

t_paquete *crear_solicitud_de_marco(uint32_t pid, uint32_t *entradas_nivel, uint32_t cantidad_entradas)
{
    t_paquete *paquete = crear_paquete(SOLICITUD_MARCO);
    buffer_add_uint32(paquete->buffer, pid);
    buffer_add_uint32(paquete->buffer, cantidad_entradas);

    for (int i = 0; i < cantidad_entradas; i++)
    {
        buffer_add_uint32(paquete->buffer, entradas_nivel[i]);
    }
    return paquete;
}

void enviar_solicitud_de_marco(uint32_t pid, uint32_t *entradas_nivel, uint32_t cantidad_entradas, int fd)
{
    t_paquete *paquete = crear_solicitud_de_marco(pid, entradas_nivel, cantidad_entradas);
    enviar_paquete(paquete, fd);
}

solicitud_de_marco *recibir_solicitud_de_marco(int fd)
{
    t_buffer *buffer = recibir_buffer(fd);
    solicitud_de_marco *solicitud = malloc(sizeof(solicitud_de_marco));

    solicitud->pid = buffer_read_uint32(buffer);
    solicitud->cantidad_entradas = buffer_read_uint32(buffer);
    solicitud->entrada_nivel = malloc(sizeof(uint32_t) * solicitud->cantidad_entradas);

    for (int i = 0; i < solicitud->cantidad_entradas; i++)
    {
        solicitud->entrada_nivel[i] = buffer_read_uint32(buffer);
    }

    eliminar_buffer(buffer);
    return solicitud;
}

/***************** MARCO********************/

void enviar_marco(int marco, int fd)
{
    enviar_int(marco, MARCO, fd);
}

int recibir_marco(int fd)
{
    int cod_op = recibir_operacion(fd);
    if (MARCO == cod_op)
    {
        return recibir_int(fd);
    }
    return -1;
}

/********************** SOLICITUD DE READ *********************/

t_paquete *crear_solicitud_read(uint32_t pid, uint32_t direccion_fisica, uint32_t tamanio)
{
    t_paquete *paquete = crear_paquete(SOLICITUD_READ);
    buffer_add_uint32(paquete->buffer, pid);
    buffer_add_uint32(paquete->buffer, direccion_fisica);
    buffer_add_uint32(paquete->buffer, tamanio);
    return paquete;
}

void enviar_solicitud_read(uint32_t pid, uint32_t direccion_fisica, uint32_t tamanio, int fd)
{
    t_paquete *paquete = crear_solicitud_read(pid, direccion_fisica, tamanio);
    enviar_paquete(paquete, fd);
}

solicitud_read *recibir_solicitud_read(int fd)
{
    t_buffer *buffer = recibir_buffer(fd);
    solicitud_read *solicitud = malloc(sizeof(solicitud_read));
    solicitud->pid = buffer_read_uint32(buffer);
    solicitud->direccion_fisica = buffer_read_uint32(buffer);
    solicitud->tamanio = buffer_read_uint32(buffer);
    eliminar_buffer(buffer);
    return solicitud;
}

/*********************** READ ***********************/

void enviar_contenido_read(char *contenido, int fd)
{
    enviar_string(contenido, CONTENIDO_READ, fd);
}

char *recibir_contenido_read(int fd)
{
    int cod_op = recibir_operacion(fd);
    if (CONTENIDO_READ == cod_op)
    {
        return recibir_string(fd);
    }
    return NULL;
}

/********************** SOLICITUD DE WRITE *********************/

t_paquete *crear_solicitud_write(uint32_t pid, uint32_t direccion_fisica, char *contenido)
{
    t_paquete *paquete = crear_paquete(SOLICITUD_WRITE);
    buffer_add_uint32(paquete->buffer, pid);
    buffer_add_uint32(paquete->buffer, direccion_fisica);
    buffer_add_string(paquete->buffer, contenido);
    return paquete;
}

void enviar_solicitud_write(uint32_t pid, uint32_t direccion_fisica, char *contenido, int fd)
{
    t_paquete *paquete = crear_solicitud_write(pid, direccion_fisica, contenido);
    enviar_paquete(paquete, fd);
}

solicitud_write *recibir_solicitud_write(int fd)
{
    t_buffer *buffer = recibir_buffer(fd);
    solicitud_write *solicitud = malloc(sizeof(solicitud_write));
    solicitud->pid = buffer_read_uint32(buffer);
    solicitud->direccion_fisica = buffer_read_uint32(buffer);
    solicitud->contenido = buffer_read_string(buffer);
    eliminar_buffer(buffer);
    return solicitud;
}

void liberar_solicitud_write(solicitud_write *solicitud)
{
    if (solicitud != NULL)
    {
        free(solicitud->contenido);
        free(solicitud);
    }
}

/********************** SOLICITUD CONTENIDO PAGINA*********************/

t_paquete *crear_solicitud_contenido_pagina(uint32_t pid, uint32_t direccion_fisica)
{
    t_paquete *paquete = crear_paquete(SOLICITUD_CONTENIDO_PAGINA);
    buffer_add_uint32(paquete->buffer, pid);
    buffer_add_uint32(paquete->buffer, direccion_fisica);
    return paquete;
}

void enviar_solicitud_contenido_pagina(uint32_t pid, uint32_t direccion_fisica, int fd)
{
    t_paquete *paquete = crear_solicitud_contenido_pagina(pid, direccion_fisica);
    enviar_paquete(paquete, fd);
}

solicitud_contenido_pagina *recibir_solicitud_contenido_pagina(int fd)
{
    t_buffer *buffer = recibir_buffer(fd);
    solicitud_contenido_pagina *solicitud = malloc(sizeof(solicitud_contenido_pagina));
    solicitud->pid = buffer_read_uint32(buffer);
    solicitud->direccion_fisica = buffer_read_uint32(buffer);
    eliminar_buffer(buffer);
    return solicitud;
}

/**********************  CONTENIDO PAGINA *********************/

void enviar_contenido_pagina(uint32_t tamanio, void *contenido, int fd)
{
    enviar_contenido(tamanio, contenido, CONTENIDO_PAGINA, fd);
}

void *recibir_contenido_pagina(int fd)
{
    int cod_op = recibir_operacion(fd);
    if (CONTENIDO_PAGINA == cod_op)
    {
        return recibir_contenido(fd);
    }
    return NULL;
}

/********************** ACTUALIZACION PAGINA *********************/

t_paquete *crear_actualizacion_pagina(uint32_t pid, uint32_t direccion_fisica, uint32_t tamanio, void *contenido)
{
    t_paquete *paquete = crear_paquete(ACTUALIZACION_PAGINA);
    buffer_add_uint32(paquete->buffer, pid);
    buffer_add_uint32(paquete->buffer, direccion_fisica);
    buffer_add_contenido(paquete->buffer, tamanio, contenido);
    return paquete;
}

void enviar_actualizacion_pagina(uint32_t pid, uint32_t direccion_fisica, uint32_t tamanio, void *contenido, int fd)
{
    t_paquete *paquete = crear_actualizacion_pagina(pid, direccion_fisica, tamanio, contenido);
    enviar_paquete(paquete, fd);
}

actualizacion_pagina *recibir_actualizacion_pagina(int fd)
{
    t_buffer *buffer = recibir_buffer(fd);
    actualizacion_pagina *actualizacion_pagina = malloc(sizeof(actualizacion_pagina));
    actualizacion_pagina->pid = buffer_read_uint32(buffer);
    actualizacion_pagina->direccion_fisica = buffer_read_uint32(buffer);
    actualizacion_pagina->contenido = buffer_read_contenido(buffer);
    eliminar_buffer(buffer);
    return actualizacion_pagina;
}

void liberar_actualizacion_pagina(actualizacion_pagina *actualizacion_pagina)
{
    if (actualizacion_pagina != NULL)
    {
        free(actualizacion_pagina->contenido);
        free(actualizacion_pagina);
    }
}