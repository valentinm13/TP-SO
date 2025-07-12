#include <utils/headers/configuracion.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>

t_config *crear_config(const char *nombre_archivo)
{
    char *current_dir = getcwd(NULL, 0);
    if (current_dir == NULL)
    {
        perror("getcwd falló");
        return NULL;
    }

    char ruta_completa[PATH_MAX];
    snprintf(ruta_completa, sizeof(ruta_completa), "%s/%s.config", current_dir, nombre_archivo);

    t_config *nuevo_config = config_create(ruta_completa);

    if (nuevo_config == NULL)
    {
        perror("No se pudo crear la config");
        exit(EXIT_FAILURE);
    }

    free(current_dir);
    return nuevo_config;
}

t_config* crear_config_puntual(const char *subcarpeta, const char *nombre_archivo)
{
    char *current_dir = getcwd(NULL, 0);
    if (current_dir == NULL)
    {
        perror("getcwd falló");
        return NULL;
    }

    char ruta_completa[PATH_MAX];
    snprintf(ruta_completa, sizeof(ruta_completa), "%s/configs/%s/%s.config", current_dir, subcarpeta, nombre_archivo);

    t_config *nuevo_config = config_create(ruta_completa);

    if (nuevo_config == NULL)
    {
        perror("No se pudo crear la config");
        exit(EXIT_FAILURE);
    }

    free(current_dir);
    return nuevo_config;
}

// Función para inicializar el logger
t_log *iniciar_logger(char* nombre_archivo, char *nombre_modulo, t_log_level nivel){
    // Crear la carpeta "logs/" si no existe
    struct stat st = {0};

    if (stat("logs", &st) == -1) {
        if (mkdir("logs", 0755) == -1) {
            perror("No se pudo crear la carpeta logs/");
            exit(EXIT_FAILURE);
        }
    }

    char ruta_log[256];

    snprintf(ruta_log, sizeof(ruta_log), "logs/%s", nombre_archivo);

    t_log *nuevo_logger = log_create(ruta_log, nombre_modulo, 1, nivel);

    if (nuevo_logger == NULL) {
        perror("No se pudo crear el logger.");
        exit(EXIT_FAILURE);
    }

    return nuevo_logger;  // Retornar el logger creado
}

char* inicializar_identificador(int argc, char* argv[], const char* nombre_modulo) {
    if (argc < 2) {
        fprintf(stderr, "Debe ingresar el identificador del módulo %s\n", nombre_modulo);
        exit(EXIT_FAILURE);
    }

    return argv[1];
}

void terminar_programa(t_log *logger, t_config *config){
	if (logger != NULL){
		log_destroy(logger);
	}
	if (config != NULL){
		config_destroy(config);
	}
}

char* config_get_string(t_config* config, t_config* config_base, char *key){
    if(config != NULL && config_has_property(config, key))
        return config_get_string_value(config, key);

    if(config_base != NULL && config_has_property(config_base, key))
        return config_get_string_value(config_base, key);
    
    fprintf(stderr, "No se pudo obtener %s de las config\n", key);
    exit(EXIT_FAILURE);
}

int config_get_int(t_config* config, t_config* config_base, char *key){
    if(config != NULL && config_has_property(config, key))
        return config_get_int_value(config, key);

    if(config_base != NULL && config_has_property(config_base, key))
        return config_get_int_value(config_base, key);
    
    fprintf(stderr, "No se pudo obtener %s de las config\n", key);
    exit(EXIT_FAILURE);
}

double config_get_double(t_config* config, t_config* config_base, char *key){
    if(config != NULL && config_has_property(config, key))
        return config_get_double_value(config, key);

    if(config_base != NULL && config_has_property(config_base, key))
        return config_get_double_value(config_base, key);
    
    fprintf(stderr, "No se pudo obtener %s de las config\n", key);
    exit(EXIT_FAILURE);
}


long config_get_long(t_config* config, t_config* config_base, char *key){
    if(config != NULL && config_has_property(config, key))
        return config_get_long_value(config, key);

    if(config_base != NULL && config_has_property(config_base, key))
        return config_get_long_value(config_base, key);
    
    fprintf(stderr, "No se pudo obtener %s de las config\n", key);
    exit(EXIT_FAILURE);
}