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
	/*************HANDSHAKE (Cliente_Servidor)*******/
	HANDSHAKE_IO_KERNEL,
	HANDSHAKE_CPU_KERNEL_DISPATCH,
	HANDSHAKE_CPU_KERNEL_INTERRUPT,
	HANDSHAKE_KERNEL_MEMORIA,
	HANDSHAKE_CPU_MEMORIA,
	/************* CODIGOS DE OPERACION ************/
	/**IO**/
	SOLICITUD_IO,
	FINALIZACION_IO,
	
	/**Memoria**/
	SOLICITUD_NUEVO_PROCESO,
	SOLICITUD_FINALIZAR_PROCESO,

	/**CPU**/
	// CPU_KERNEL_DISPATCH,
	// CPU_KERNEL_INTERRUPT,
	
	SOLICITUD_CPU,
	FINALIZACION_CPU,

	SOLICITUD_INSTRUCCION,
	INSTRUCCION,

	// /*************** SYSCALLS ***********************/
	SYSCALL_IO,
	SYSCALL_INIT_PROC,
	SYSCALL_DUMP_MEMORY,
	SYSCALL_EXIT,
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

t_paquete* crear_paquete(op_code);
void enviar_paquete(t_paquete* paquete, int socket_cliente);
void eliminar_paquete(t_paquete* paquete);
void* serializar_paquete(t_paquete* paquete, int bytes);

t_buffer* crear_buffer_por_size(uint32_t size);
t_buffer* crear_buffer();
t_buffer* recibir_buffer(int fd_cliente);
void eliminar_buffer(t_buffer* buffer);

void buffer_add_int(t_buffer *buffer, int data);
int buffer_read_int(t_buffer *buffer);
void buffer_add_uint32(t_buffer *buffer, uint32_t data);
uint32_t buffer_read_uint32(t_buffer *buffer);
void buffer_add_string(t_buffer *buffer, char *string);
char *buffer_read_string(t_buffer *buffer);

void liberar_conexion(int socket_cliente);

void enviar_respuesta_ok(int fd_cliente);
void enviar_respuesta_error(int fd_cliente);
bool recibir_respuesta_ok(int fd_cliente);

#endif


