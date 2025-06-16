#ifndef UTILS_SERIALIZACION_H_
#define UTILS_SERIALIZACION_H_

#include<stdlib.h>
#include<string.h>
#include<signal.h>
#include<sys/socket.h>
#include<unistd.h>
#include<netdb.h>
#include<commons/log.h>

typedef enum{
	OK,
	ERROR,
	/*************HANDSHAKE (Cliente-Servidor)*******/
	HANDSHAKE_IO_KERNEL,
	HANDSHAKE_CPU_KERNEL_DISPATCH,
	HANDSHAKE_CPU_KERNEL_INTERRUPT,
	HANDSHAKE_KERNEL_MEMORIA,
	HANDSHAKE_CPU_MEMORIA,
	/************* CODIGOS DE OPERACION ************/
	/**** Kernel - IO ****/
	SOLICITUD_IO,
	FINALIZACION_IO,
	
	/**** Kernel - Memoria ****/
	SOLICITUD_NUEVO_PROCESO,
	SOLICITUD_FINALIZAR_PROCESO,
	SOLICITUD_SUSPENSION_PROCESO,
	SOLICITUD_DES_SUSPENSION_PROCESO,
	MEMORY_DUMP,

	/**** CPU - Kernel ****/
	PROCESO_A_EXEC,
	DESALOJO_INTERRUPCION,
	INTERRUPCION,

	/**** SYSCALLS - CPU - Kernel ****/
	SYSCALL_IO,
	SYSCALL_INIT_PROC,
	SYSCALL_DUMP_MEMORY,
	SYSCALL_EXIT,

	/**** CPU - Memoria****/
	SOLICITUD_INSTRUCCION,
	INSTRUCCION,
	SOLICITUD_MARCO,
	MARCO,
	SOLICITUD_READ,
	CONTENIDO_READ,
	SOLICITUD_WRITE,
	SOLICITUD_CONTENIDO_PAGINA,
	CONTENIDO_PAGINA,
	ACTUALIZACION_PAGINA
}op_code;

typedef struct {
    uint32_t size; // Tamaño del payload
    uint32_t offset; // Desplazamiento dentro del payload
    void* stream; // Payload
} t_buffer;

typedef struct
{
	op_code codigo_operacion;
	t_buffer* buffer;
} t_paquete;

op_code recibir_operacion(int fd_cliente);
void liberar_conexion(int socket_cliente);

/******************** PAQUETE ************************/
t_paquete* crear_paquete(op_code);
void enviar_paquete(t_paquete* paquete, int socket_cliente);
void eliminar_paquete(t_paquete* paquete);
void* serializar_paquete(t_paquete* paquete, int bytes);

/******************** BUFFER ************************/
t_buffer* crear_buffer_por_size(uint32_t size);
t_buffer* crear_buffer();
t_buffer* recibir_buffer(int fd_cliente);
void eliminar_buffer(t_buffer* buffer);

void buffer_add(t_buffer *buffer, void *data, uint32_t size);
void buffer_read(t_buffer *buffer, void *data, uint32_t size);

void buffer_add_int(t_buffer *buffer, int data);
int buffer_read_int(t_buffer *buffer);
void buffer_add_uint32(t_buffer *buffer, uint32_t data);
uint32_t buffer_read_uint32(t_buffer *buffer);
void buffer_add_string(t_buffer *buffer, char *string);
char *buffer_read_string(t_buffer *buffer);
void buffer_add_contenido(t_buffer *buffer,uint32_t tamanio,void *contenido);
void *buffer_read_contenido(t_buffer *buffer);

/******************** RESPUESTA ************************/

void enviar_respuesta_ok(int fd_cliente);
void enviar_respuesta_error(int fd_cliente);
bool recibir_respuesta_ok(int fd_cliente);

/****************** ENVIO DE unit32_t ******************/

void enviar_uint32_t(uint32_t valor,op_code op_code,int fd);
uint32_t recibir_uint32_t(int fd);

/****************** ENVIO DE int ******************/

void enviar_int(uint32_t valor,op_code op_code,int fd);
int recibir_int(int fd);


/****************** ENVIO DE STRING ******************/

void enviar_string(char* valor,op_code op_code,int fd);
char* recibir_string(int fd);

/****************** ENVIO DE CONTENIDO(VOID*) ******************/

void enviar_contenido(uint32_t tamanio,void* contenido,op_code op_code,int fd);
void* recibir_contenido(int fd);

#endif


