//Возвращает копию строки (str), преобразованной в нижний регистр. В случае
//какой-либо ошибки следует вернуть значение NULL

#include "s21_string.h"

void *s21_to_lower(const char *str) {
  char *res = s21_NULL;
  if (str != s21_NULL) {
    int y = 0;
    res = (char *)malloc((s21_strlen(str) + 1) * sizeof(char));
    if (!res)
      exit(0);
    for (int i = 0; str[i] != '\0'; i++) {
      if (str[i] >= 65 && str[i] <= 91) {
        res[i] = str[i] + 32;
      } else {
        res[i] = str[i];
      }
      ++y;
    }
    res[y] = '\0';
  }
  return res;
}
