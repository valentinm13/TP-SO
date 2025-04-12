#include <utils/conexiones/servidor.h>

int iniciar_servidor(char* puerto) {
    int socket_servidor;
    struct addrinfo hints, *server_info;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_flags = AI_PASSIVE;

    error_check_abort(getaddrinfo(NULL, puerto, &hints, &server_info),
        "Error al obtener informacion del servidor");

    socket_servidor = socket(server_info->ai_family,
                             server_info->ai_socktype,
                             server_info->ai_protocol);
    error_check_abort(socket_servidor, 
        "Error al crear socket del servidor");

	error_check_abort(setsockopt(socket_servidor, SOL_SOCKET, SO_REUSEPORT, &(int){1}, sizeof(int)),
        "Error al configurar puerto %s como reusable", puerto);

    error_check_abort(bind(socket_servidor, server_info->ai_addr, server_info->ai_addrlen),
        "Error al bindear socket al puerto %s", puerto);

    error_check_abort(listen(socket_servidor, SOMAXCONN), 
        "Error al setear el socket del servidor en modo escucha");

    freeaddrinfo(server_info);
    return socket_servidor;
}

int esperar_cliente(int socket_servidor) {
	int socket_cliente = accept(socket_servidor, NULL, NULL);
	return socket_cliente;
}