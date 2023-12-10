#include "s21_string.h"

// Вычисляет длину начального сегмента str1, который полностью состоит из символов, не входящих в str2.

s21_size_t s21_strcspn(const char* str1, const char* str2) 
{
  char* scstr = (char*)str1;
  s21_size_t k = 0; //для подсчета длины начального участка строки str1

  for (; str1[k]; ++k) { 
    if (!s21_strspn(scstr, str2)) { 
      ++scstr; 
    } else { 
    }
  }
  return k;
}
