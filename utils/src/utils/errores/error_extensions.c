#include "error_extensions.h"

void error_show_abort (char* message, ...){
    error_show(message);
    abort();
}

void error_check (int err, bool abort_flag, char* message, ...){
    if(err == -1) {
        error_show(message);
        if (abort_flag)
            abort();
    }
}

void error_check_abort (int err, char* message, ...){
    error_check(err, true, message);
}