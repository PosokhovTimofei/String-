#include "s21_string.h"

void *s21_insert(const char *src, const char *str, s21_size_t start_index) {
  char *res = s21_NULL;
  if (src && str) {
    s21_size_t lenght_src = s21_strlen(src);
    s21_size_t lenght_str = s21_strlen(str);
    s21_size_t lenght_res = lenght_src + lenght_str;
    if (start_index <= lenght_res) {
      res = malloc(sizeof(char) * (lenght_res + 1));
      if (str == s21_NULL && start_index == 0) {
        s21_strncpy(res, src, s21_strlen(src));
      } else {
        for (s21_size_t i = 0, m = 0, n = 0; i < lenght_res; i++) {
          if (i < start_index || i >= start_index + lenght_str) {
            res[i] = src[n];
            n++;
          } else {
            res[i] = str[m];
            m++;
          }
        }
      }
      res[lenght_res] = '\0';
    }
  } else if (str) {
    if ((int)s21_strlen(str) > 0) {
      res = malloc(s21_strlen(str) * sizeof(char));
      s21_strncpy(res, str, s21_strlen(str));
    }
  }
  return res;
}
