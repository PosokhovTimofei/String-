#ifndef S21_STRING
#define S21_STRING

#define s21_size_t unsigned long long 
#define s21_NULL (void*)0

#include <stdio.h>
#include <locale.h>
#include <stdlib.h>


//Поиск

//Сравнение

//Вспомогательные (включая копирование)
char *s21_strtok(char *str, const char *delim);
char *s21_strcpy(char *dest, const char *src);
char *s21_strncat(char *dest, const char *src, s21_size_t n);


//Вычисление
s21_size_t s21_strlen(const char *str);
s21_size_t s21_strcspn(const char *str1, const char *str2);

#endif

