#include "s21_string.h"

int find_index(const char *src, const char *trim_chars, int ind) {
  ind = ind - 1;
  int resualt = 0;
  int lenght = s21_strlen(trim_chars);
  for (int i = 0; i < lenght; i++) {
    if (src[ind] == trim_chars[i])
      resualt = 1;
  }
  return resualt;
}

void *s21_trim(const char *src, const char *trim_chars) {
  char *new_str = s21_NULL;
  if (src) {
    if (trim_chars && trim_chars[0]) {
      int left = 1, len = s21_strlen(src), right = len;
      while (find_index(src, trim_chars, left))
        left++;
      if (left != right) {
        while (find_index(src, trim_chars, right))
          right--;
      }
      int new_len = right - left;
      new_str = malloc(sizeof(char) * new_len + 1);
      if (new_str) {
        for (int i = left - 1, j = 0; i <= right; i++, j++) {
          new_str[j] = src[i];
        }
        new_str[new_len + 1] = '\0';
      } else {
        new_str = "";
      }
    } else {
      new_str = s21_trim(src, "\t\n");
    }
  }
  return new_str;
}