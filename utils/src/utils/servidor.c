#include <utils/headers/servidor.h>

int iniciar_servidor(char *puerto, t_log* log, char* nombre_servidor) {
    int socket_servidor;
    struct addrinfo hints, *servinfo;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    int err = getaddrinfo(NULL, puerto, &hints, &servinfo);
    if (err != 0) {
        log_error(log, "getaddrinfo: %s", gai_strerror(err));
        exit(EXIT_FAILURE);
    }

    socket_servidor = socket(servinfo->ai_family, servinfo->ai_socktype, servinfo->ai_protocol);
    if (socket_servidor == -1) {
        log_error(log, "Error al crear socket");
        freeaddrinfo(servinfo);
        exit(EXIT_FAILURE);
    }

    if (bind(socket_servidor, servinfo->ai_addr, servinfo->ai_addrlen) == -1) {
        log_error(log, "Error en bind");
        freeaddrinfo(servinfo);
        close(socket_servidor);
        exit(EXIT_FAILURE);
    }
    
    if (listen(socket_servidor, SOMAXCONN) == -1) {
        log_error(log, "Error en listen");
        freeaddrinfo(servinfo);
        close(socket_servidor);
        exit(EXIT_FAILURE);
    }

    freeaddrinfo(servinfo);
    log_debug(log, "Servidor %s escuchando en puerto %s", nombre_servidor, puerto);
    return socket_servidor;
}

int esperar_cliente(int socket_servidor, t_log* log) {
    int socket_cliente = accept(socket_servidor, NULL, NULL);
    if (socket_cliente > 0) {
        log_debug(log, "¡Se conectó un cliente! fd:%d", socket_cliente);
    }
    return socket_cliente;
}

int iniciar_servidor_en_hilo(char* puerto, t_log* log, char* nombre_servidor, cliente_handler_fn handler, bool join){ // en hilo detach
    int fd_escucha = iniciar_servidor(puerto, log, nombre_servidor);

    args_servidor_t * args = crear_args_servidor(log,fd_escucha,handler);
    pthread_t hilo;
    if (pthread_create(&hilo, NULL, aceptar_conexiones_multihilo,args ) != 0) {
        log_error(log, "No se pudo crear hilo para servidor %s", nombre_servidor);
        close(fd_escucha);
        free(args);
    }
    if(join){
        pthread_join(hilo,NULL);
    }
    else {
        pthread_detach(hilo);
    }
    return fd_escucha;
}

void* aceptar_conexiones_multihilo(void* argumentos) {
    args_servidor_t* args = (args_servidor_t*) argumentos;
    t_log* log = args->log;
    int fd_escucha = args->fd_escucha;
    cliente_handler_fn handler = args->handler;
    free(args);  // Ya no lo necesitamos

    while (1) {
        int* fd_cliente = malloc(sizeof(int));
        if (!fd_cliente) {
            log_error(log, "No se pudo reservar memoria para el fd");
            continue;
        }

        
        *fd_cliente = esperar_cliente(fd_escucha,log);

        if (*fd_cliente == -1) {
            free(fd_cliente);
            // El socket de escucha fue cerrado o hubo error, salgo del loop para terminar el hilo
            log_debug(log, "Socket de escucha cerrado o error al aceptar cliente, terminando hilo de servidor.");
            break;
        }

        pthread_t hilo_cliente;
        if (pthread_create(&hilo_cliente, NULL, handler, fd_cliente) != 0) {
            log_error(log, "Error al crear hilo para cliente fd[%d]", *fd_cliente);
            free(fd_cliente);
        } else {
            pthread_detach(hilo_cliente);
        }
    }

    return NULL;
}

args_servidor_t* crear_args_servidor(t_log* log, int fd_escucha, cliente_handler_fn handler) {
    args_servidor_t* args = malloc(sizeof(args_servidor_t));
    if (args == NULL) {
        log_error(log,"No se pudo crear args_servidor para el fd[%d]",fd_escucha);
        return NULL; 
    }
    args->log = log;
    args->fd_escucha = fd_escucha;
    args->handler = handler;
    return args;
}