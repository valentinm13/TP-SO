#ifndef UTILS_CONFIGURACION_H
#define UTILS_CONFIGURACION_H

#include <commons/config.h>
#include <commons/log.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <limits.h>
#include <unistd.h>


t_log *iniciar_logger(char* nombre_archivo, char *nombre_modulo, t_log_level nivel);
t_config* crear_config(const char *nombre_archivo);
t_config* crear_config_puntual(const char *subcarpeta, const char *nombre_archivo);
void terminar_programa(t_log *logger, t_config *config);
char* inicializar_identificador(int argc, char* argv[], const char* nombre_modulo);

char* config_get_string(t_config* config, t_config* config_base, char *key);
int config_get_int(t_config* config, t_config* config_base, char *key);
double config_get_double(t_config* config, t_config* config_base, char *key);
long config_get_long(t_config* config, t_config* config_base, char *key);

#endif