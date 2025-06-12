#include <utils/headers/cpu-memoria.h>


void enviar_solicitud_instruccion(uint32_t pid,uint32_t pc, int fd_cliente){
    t_paquete * paquete = crear_paquete(SOLICITUD_INSTRUCCION);
    buffer_add_uint32(paquete->buffer,pid);
    buffer_add_uint32(paquete->buffer,pc);
    enviar_paquete(paquete,fd_cliente);
}

solicitud_memoria* recibir_solicitud_instruccion(int fd_cliente){
    t_buffer* buffer = recibir_buffer(fd_cliente);
    solicitud_memoria* solicitud = malloc(sizeof(solicitud_memoria));
    solicitud -> pid= buffer_read_uint32(buffer);
    solicitud -> pc = buffer_read_uint32(buffer);
    
    eliminar_buffer(buffer);
    return solicitud;
}

void enviar_instruccion(char* codigo, char** parametros, int fd_cliente){
    t_paquete* paquete = crear_paquete(INSTRUCCION);
    buffer_add_string(paquete->buffer,codigo);
    if(parametros !=NULL){
        for(int i = 0; parametros[i] != NULL; i++){
            buffer_add_string(paquete->buffer,parametros[i]);
        }
    }
    enviar_paquete(paquete, fd_cliente);
}

t_buffer* recibir_instruccion(int fd_cliente) {
    int cod_op = recibir_operacion(fd_cliente);
    if(INSTRUCCION == cod_op){
        t_buffer* buffer = recibir_buffer(fd_cliente);
        return buffer;
    }

    return NULL;
}

/*********************** SOLICITUD DE MARCO *********************/