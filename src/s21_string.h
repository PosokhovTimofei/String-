#ifndef S21_STRING
#define S21_STRING

#define s21_size_t unsigned long long 
#define s21_NULL (void*)0

#include <stdio.h>
#include <locale.h>
#include <stdlib.h>


//Поиск
void *s21_memset(void *str, int c, size_t n);

//Сравнение

//Вспомогательные (включая копирование)

char *s21_strtok(char *str, const char *delim);
//char *s21_strcpy(char *dest, const char *src);
char* s21_strncpy(char* dest, const char* src, s21_size_t n);
char *s21_strncat(char *dest, const char *src, s21_size_t n);
char *s21_strerror(int errnum);


char *s21_strpbrk(const char *s, const char *accept);
void *s21_memchr(const void *str, int c, s21_size_t n);

//Вычисление
s21_size_t s21_strlen(const char *str);
s21_size_t s21_strspn(const char* str1, const char* str2);
s21_size_t s21_strcspn(const char *str1, const char *str2);


// SPRINTF
typedef struct flags
{
    int c;     //
    int d;     //
    int f;     //
    int s;     // СПЕЦИФИКАТОРЫ
    int u;     //
    int h;     //
    int l;     //
    int plus;       //Перед положительными числами выводится знак '+'
    int minus;      //Результат преобразования выравнивается по левому краю 
    int space;      //Если не указан модификатор '+', то перед положительными будет выводиться пробел.
    int width;      //ширина
    int point;      //флаг точки
    int accuracy;   //точность
    int error;      //хз пока

}flags;

int s21_sprintf(char*str, const char* format, ...);  //главная
const char* parser(const char* format, flags* flg);     //заносит данные в структуру
char* output_spec(flags* flg, char* str,  va_list arguments);     //
int size_of_argument_int(flags* flg, long int a);                          // считает количестово элементов для внесения в str для d и u
int size_of_argument_c_s(flags* flg, char* b);                     // считает количестово элементов для внесения в str для с и s
char* add_in_str_s_c(flags* flg, char* str, va_list arguments);
char* add_in_str_d_u(flags* flg, char* str, va_list arguments);
char* add_flags_d_u(char* arr, flags* flg, long int a, int cp_size);




#endif
