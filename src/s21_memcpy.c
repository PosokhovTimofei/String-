#include "s21_string.h"

void *s21_memcpy(void *dest, const void *src, s21_size_t n) {
  for (s21_size_t countcs = 0; countcs < n; countcs++) {
    ((char *)dest)[countcs] = ((char *)src)[countcs];
  }
  return dest;
}