#include <utils/headers/cliente.h>

int crear_conexion(char *ip, char* puerto, t_log* log)
{
    struct addrinfo hints, *server_info;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    int resultado_getaddrinfo = getaddrinfo(ip, puerto, &hints, &server_info);
    if (resultado_getaddrinfo != 0) {
        log_error(log, "Error en getaddrinfo: %s", gai_strerror(resultado_getaddrinfo));
        return -1;
    }

    int socket_cliente = socket(server_info->ai_family,
                                server_info->ai_socktype,
                                server_info->ai_protocol);
    if (socket_cliente == -1) {
        log_error(log, "Error al crear el socket: %s", strerror(errno));
        freeaddrinfo(server_info);
        return -1;
    }

    int resultado_connect = connect(socket_cliente, server_info->ai_addr, server_info->ai_addrlen);
    if (resultado_connect == -1) {
        log_error(log, "Error al conectar al servidor (%s:%s): %s", ip, puerto, strerror(errno));
        close(socket_cliente);  // Importante cerrar si falló
        freeaddrinfo(server_info);
        return -1;
    }

    log_debug(log, "Conectado correctamente a %s:%s", ip, puerto);
    freeaddrinfo(server_info);
    return socket_cliente;
}


