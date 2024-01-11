#include "s21_string.h"

int s21_memcmp(const void *str1, const void *str2, s21_size_t n) {
  const unsigned char *p1 = str1;
  const unsigned char *p2 = str2;
  int result = 0;

  while (n--) {
    if (*p1 != *p2) {
      result = (int)(*p1) - (int)(*p2);
      break;
    }
    p1++;
    p2++;
  }

  return result;
}
