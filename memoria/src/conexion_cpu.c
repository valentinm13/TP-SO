#include "../headers/conexion_cpu.h"

void atender_CPU(int fd){ 
    while(1){
        int cop_op = recibir_operacion(fd); 
        switch (cop_op){
            case SOLICITUD_INSTRUCCION:
                atender_solicitud_de_instruccion(fd);
                break;

            case ERROR:
                log_error(memoria_log,"El cliente CPU con el fd : %d se ha desconectado ....",fd);
                return;
                break;
            default:
                log_error(memoria_log,"Operacion desconocida.Enviada por CPU en el fd: %d",fd);
                break;
        }
    }
}