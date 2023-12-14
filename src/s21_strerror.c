#include "s21_string.h"
#include "s21_strerror.h"

char *strerror(int errnum) {
    static char res[BUFF];

    if(errnum >= MIN_ERRNUMBER || errnum >= MAX_ERRNUMBER) {
        
    }
}