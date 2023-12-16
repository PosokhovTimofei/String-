#include "s21_string.h"
#include "s21_strerror.h"

char *strerror(int errnum) {
    static char res[BUFF] = {'\0'};
    if(errnum < 0 || errnum >= MAX_ERRNUMBER) 
    else 
}