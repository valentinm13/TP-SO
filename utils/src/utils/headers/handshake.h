#ifndef UTILS_HANDSHAKE_H
#define UTILS_HANDSHAKE_H

#include "serializacion.h"

/**************************** HANDSHAKE + ID ****************************/
// Libera la conexion en caso de error.
bool realizar_handshake_id(int fd_cliente,char* identificador,op_code op_code,t_log* log, char* nombre_puerto);

void enviar_handshake_id(int fd_cliente,char* identificador,op_code op_code);
t_paquete* crear_handshake_id(char* identificador,op_code op_code);
char* recibir_handshake_id(int fd_cliente, op_code codigo, t_log* log, char* nombre_puerto);

/******************************* HANDSHAKE ******************************/
bool recibir_respuesta_handshake(int fd_cliente,t_log* log, char* nombre_puerto);
void enviar_respuesta_handshake_ok(t_log* log, int fd_cliente, char* nombre_puerto);
void enviar_respuesta_handshake_error(t_log* log, int fd_cliente);
bool realizar_handshake(int fd_cliente,op_code cod_op,t_log* log, char* nombre_puerto);

void enviar_respuesta_ok(int fd_cliente);
void enviar_respuesta_error(int fd_cliente);
bool recibir_respuesta_ok(int fd_cliente);


/******************************** SOLICITUD MEMORIA ***************************/

t_paquete* crear_solicitud_proceso_memoria(uint32_t pid, uint32_t tamanio, char* fileName);
t_paquete* crear_solicitud_finalizar_proceso_memoria(uint32_t pid);
/******************************** KERNEL - CPU ***************************/
typedef struct {
    uint32_t pid;
    uint32_t pc;
} kernel_dispatch;

kernel_dispatch* recibir_dispatch(int fd_cliente);
void enviar_dispatch(int fd_cliente, int pid, int pc);


/******************** SOLICITUD CPU - MEMORIA ***************/

typedef struct {
    uint32_t pid;
    uint32_t pc;
}solicitud_memoria;

t_paquete* crear_solicitud_memoria(uint32_t pid, uint32_t pc);
void enviar_solicitud_memoria(uint32_t pid,uint32_t pc, int fd_cliente);
solicitud_memoria* recibir_solicitud_memoria(int fd_cliente);
#endif