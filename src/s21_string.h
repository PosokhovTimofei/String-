#ifndef S21_STRING
#define S21_STRING

#define s21_size_t unsigned long long 
#define s21_NULL (void*)0

#include <stdio.h>
#include <locale.h>
#include <stdlib.h>

char *s21_strtok(char *str, const char *delim);

#endif