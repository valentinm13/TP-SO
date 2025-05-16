#include "../headers/conexion_memoria.h"

// Conexion a memoria - EFIMERA

int conectar_a_memoria(){ 
    int fd_memoria = crear_conexion(IP_MEMORIA,PUERTO_MEMORIA,kernel_log);
    if(fd_memoria >= 0){
        if(realizar_handshake(fd_memoria,HANDSHAKE_KERNEL_MEMORIA,kernel_log,"Memoria")){
            return fd_memoria;
            }
        }
    return -1;
}

