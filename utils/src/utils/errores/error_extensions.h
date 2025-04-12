#ifndef UTILS_ERRORES_ERROREXTENSIONS_H_
#define UTILS_ERRORES_ERROREXTENSIONS_H_

#include<commons/error.h>
#include<stdlib.h>
#include<stdbool.h>

/**
* @brief Aborta la ejecucion del programa enviando el mensaje
         de error por stderr.
* @param message Mensaje de error para enviar por stderr.
*/
void error_show_abort (char* message, ...);

/**
* @brief Checkea si hay error y de haberlo lo envia por stderr.
* @param err variable sobre la cual se valida si hay error, si vale -1 se asume error.
* @param message Mensaje de error para enviar por stderr.
* @param abort_flag flag indicando si abortar la ejecucion del programa o no cuando haya un error.
*/
void error_check (int err, bool abort_flag, char* message, ...);

/**
* @brief Llama a error_check con abort_flag en true.
* @param err variable sobre la cual se valida si hay error, si vale -1 se asume error.
* @param message Mensaje de error para enviar por stderr.
*/
void error_check_abort (int err, char* message, ...);

#endif