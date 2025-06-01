#include <utils/headers/serializacion.h>

op_code recibir_operacion(int fd_cliente){
    op_code codigo;
    if (recv(fd_cliente, &codigo, sizeof(op_code), MSG_WAITALL) <= 0) {
        liberar_conexion(fd_cliente);
        return ERROR;
    }
    return codigo;
}

void liberar_conexion(int fd_cliente){
    if (fd_cliente >= 0) {
        close(fd_cliente);
    }
}

/*******************************************************************************************************/
/*                                                                                                     */
/*                                       ⬤ BUFFER ⬤                                                  */
/*                                                                                                     */
/*******************************************************************************************************/

t_buffer* crear_buffer() {
    t_buffer* buffer = malloc(sizeof(t_buffer));
    buffer->size = 0;
    buffer->offset = 0;
    buffer->stream = NULL;
    return buffer;
}

t_buffer* crear_buffer_por_size(uint32_t size){
    t_buffer* buffer = crear_buffer();
    buffer->size = size;
    buffer->stream = malloc(size);
    return buffer;
}

void eliminar_buffer(t_buffer* buffer){
    if (buffer == NULL) return;

    if (buffer->stream != NULL) {
        free(buffer->stream);
    }
    free(buffer);
}

t_buffer* recibir_buffer(int fd_cliente){
	t_buffer* buffer;
	uint32_t size;

	recv(fd_cliente, &size, sizeof(uint32_t), MSG_WAITALL); // Recibo tamanio del buffer
	buffer = crear_buffer_por_size(size);
	recv(fd_cliente, buffer->stream, size, MSG_WAITALL);

	return buffer;
}

///////////////////////////////////////////////////////////////////////

void buffer_add(t_buffer *buffer, void *data, uint32_t size) {
    buffer->stream = realloc(buffer->stream, buffer->offset + size);
    memcpy(buffer->stream + buffer->offset, data, size);
    buffer->offset += size; // Avanzamos el offset
	buffer->size = buffer->offset;
};

void buffer_read(t_buffer *buffer, void *data, uint32_t size) {
    // Verificamos si hay suficientes datos en el buffer
    if (buffer->offset + size > buffer->size) {
        return;
    }
    memcpy(data, (char *)buffer->stream + buffer->offset, size);
    buffer->offset += size; // Avanzamos el offset
}


void buffer_add_int(t_buffer *buffer, int data) {
    buffer_add(buffer, &data, sizeof(int));
}

int buffer_read_int(t_buffer *buffer) {
    int data;
    buffer_read(buffer, &data, sizeof(int));
    return data;
}


void buffer_add_uint32(t_buffer *buffer, uint32_t data) {
    buffer_add(buffer, &data, sizeof(uint32_t));
}

uint32_t buffer_read_uint32(t_buffer *buffer) {
    uint32_t data;
    buffer_read(buffer, &data, sizeof(uint32_t));
    return data;
}

void buffer_add_string(t_buffer *buffer, char *string) {
    // Calculamos la longitud del string (incluyendo el '\0')
    uint32_t length = strlen(string) + 1;

    // Primero agregamos la longitud del string
    buffer_add_uint32(buffer, length);

    // Luego agregamos el string en sí (incluye el '\0')
    buffer_add(buffer, string, length);
}

char *buffer_read_string(t_buffer *buffer) {
    // Leemos la longitud del string
    uint32_t length = buffer_read_uint32(buffer);

    // Reservamos memoria para el string (incluye el '\0')
    char *string = malloc(length);
    if (string == NULL) {
        return NULL; 
    }

    // Leemos el string del buffer
    buffer_read(buffer, string,length);

    return string;
}

/*******************************************************************************************************/
/*                                                                                                     */
/*                                       ⬤ PAQUETE ⬤                                                  */
/*                                                                                                     */
/*******************************************************************************************************/

t_paquete* crear_paquete(op_code op_code){
	t_paquete* paquete = malloc(sizeof(t_paquete));
	paquete->codigo_operacion = op_code;
	paquete->buffer = crear_buffer();
	return paquete;
}

void eliminar_paquete(t_paquete* paquete) {
    if (paquete == NULL) return;

    eliminar_buffer(paquete->buffer);
    free(paquete);
}

void* serializar_paquete(t_paquete* paquete, int bytes){
	void * paquete_serializado = malloc(bytes);
	int desplazamiento = 0;

	memcpy(paquete_serializado + desplazamiento, &(paquete->codigo_operacion), sizeof(uint32_t));
	desplazamiento+= sizeof(uint32_t);
	if(paquete->buffer->size > 0){
        memcpy(paquete_serializado + desplazamiento, &(paquete->buffer->size), sizeof(uint32_t));
	    desplazamiento+= sizeof(uint32_t);
	    memcpy(paquete_serializado + desplazamiento, paquete->buffer->stream, paquete->buffer->size);
	    desplazamiento+= paquete->buffer->size;
    }
	return paquete_serializado;
}

void enviar_paquete(t_paquete* paquete, int fd_cliente){
    int bytes = sizeof(uint32_t); // bytes del OP-CODE
    if(paquete->buffer->size > 0) bytes +=  sizeof(uint32_t) + paquete->buffer->size; // bytes del tamaño del buffer y bytes del contenido
	void* a_enviar = serializar_paquete(paquete, bytes);

	send(fd_cliente, a_enviar, bytes, 0);

	free(a_enviar);
    eliminar_paquete(paquete);
}

/******************** RESPUESTA ************************/

void enviar_respuesta_ok(int fd_cliente){
    op_code respuesta_ok = OK;
    send(fd_cliente,&respuesta_ok,sizeof(op_code),0);
}

void enviar_respuesta_error(int fd_cliente){
    op_code respuesta_error = ERROR;
    send(fd_cliente,&respuesta_error,sizeof(op_code),0);
    liberar_conexion(fd_cliente);
}

bool recibir_respuesta_ok(int fd_cliente){
    op_code respuesta;
    recv(fd_cliente,&respuesta,sizeof(op_code),MSG_WAITALL);
    if(respuesta == OK){
        return true;
    }
    return false;
}

/****************** ENVIO DE unit32_t ******************/

t_paquete* crear_paquete_unit32_t(uint32_t valor,op_code op_code){
    t_paquete * paquete = crear_paquete(op_code);
    buffer_add_uint32(paquete->buffer,valor);
    return paquete;
}

void enviar_unit32_t(uint32_t valor,op_code op_code,int fd){
    t_paquete* paquete = crear_paquete_unit32_t(valor,op_code);
    enviar_paquete(paquete,fd);
}

uint32_t recibir_unit32_t(int fd){
    t_buffer* buffer = recibir_buffer(fd);
    uint32_t pid = buffer_read_uint32(buffer);
    eliminar_buffer(buffer);
    return pid;
}