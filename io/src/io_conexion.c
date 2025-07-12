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
    while(1){
        int cop_op = recibir_operacion(fd_cliente);
        switch (cop_op){
            case SOLICITUD_IO:
                realizar_solicitud_io(fd_cliente);
                break;
            case ERROR:
                log_error(io_log,"El cliente fd[%d] se ha desconectado ....",fd_cliente);
                return;
            default:
                log_warning(io_log,"Operacion desconocida.Enviada por el fd: %d",fd_cliente);
                break;
        }
    }
}

void realizar_solicitud_io(int fd_cliente){
    solicitud_io* solicitud_io = recibir_solicitud_io(fd_cliente);
    log_info(io_log,"## PID: <%d> - Inicio de IO - Tiempo: <%d>.",solicitud_io->pid,solicitud_io->tiempo);
    usleep(solicitud_io->tiempo*1000); // El tiempo esta en milisegundos
    log_info(io_log,"## PID: <%d> - Fin de IO",solicitud_io->pid);
    enviar_finalizacion_io(solicitud_io->pid,fd_cliente);
    free(solicitud_io);
}