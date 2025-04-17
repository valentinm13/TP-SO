#include "../headers/io_conexion.h"


void iniciar_conexion(){
    int fd = crear_conexion(IP_KERNEL,PUERTO_KERNEL,io_log);
    if(fd >= 0){
        if(realizar_handshake_id(fd,identificador,HANDSHAKE_IO_KERNEL,io_log,"kernel-io")){
            atender_kernel(fd);
            }
        else{
            liberar_conexion(fd);
        }
    }
}


void atender_kernel(int fd_cliente){
    bool control_key = 1;
    while(control_key){
        int cop_op = recibir_operacion(fd_cliente);
        switch (cop_op){
            case ERROR:
                log_error(io_log,"El cliente fd[%d] se ha desconectado ....",fd_cliente);
                control_key = 0;
                break;
            default:
                log_warning(io_log,"Operacion desconocida.Enviada por el fd: %d",fd_cliente);
                break;
        }
    }

}
