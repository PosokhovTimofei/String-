#include "s21_strerror.h"

#include "s21_string.h"

char *s21_strerror(int errnum) {
  static char res[BUFF] = {'\0'};
  if (errnum < 0 || errnum >= MAX_ERRNUMBER) {
    s21_sprintf(res, "Unknown error: %d", errnum);
  } else
    s21_strncpy(res, ((char *)errorLIST[errnum]),
                s21_strlen(errorLIST[errnum]));

  return res;
}
