#ifndef S21_STRING
#define S21_STRING

#define s21_size_t unsigned long long
#define s21_NULL (void *)0

#include <ctype.h>
#include <locale.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

//Поиск
void *s21_memset(void *str, int c, size_t n);
char *s21_strchr(const char *str, int c);
char *s21_strrchr(const char *str, int c);
char *s21_strstr(const char *haystack, const char *needle);

//Сравнение
void *s21_memcpy(void *dest, const void *src, s21_size_t n);
int s21_memcmp(const void *str1, const void *str2, s21_size_t n);
int s21_strncmp(const char *str1, const char *str2, s21_size_t n);

//Вспомогательные (включая копирование)

char *s21_strtok(char *str, const char *delim);
char *s21_strncpy(char *dest, const char *src, s21_size_t n);
char *s21_strncat(char *dest, const char *src, s21_size_t n);
char *s21_strerror(int errnum);

char *s21_strpbrk(const char *s, const char *accept);
void *s21_memchr(const void *str, int c, s21_size_t n);

//Вычисление
s21_size_t s21_strlen(const char *str);
s21_size_t s21_strspn(const char *str1, const char *str2);
s21_size_t s21_strcspn(const char *str1, const char *str2);

//Бонус(С#)
void *s21_insert(const char *src, const char *str, s21_size_t start_index);
void *s21_trim(const char *src, const char *trim_chars);
int find_index(const char *src, const char *trim_chars, int ind);
void *s21_to_lower(const char *str);
void *s21_to_upper(const char *str);

int s21_sscanf(const char *str, const char *format, ...);

// SPRINTF
typedef struct flags {
  int c;        //
  int d;        //
  int f;        //
  int u;        //
  int s;        // СПЕЦИФИКАТОРЫ
  int percent;  //
  int i;        //
  int e;        //
  int E;        //
  int g;
  int G;
  int o;     //
  int x;     //
  int X;     //
  int p;     //
  int n;     //
  int h;     //
  int l;     //
  int L;     //
  int plus;  //Перед положительными числами выводится знак '+'
  int minus;  //Результат преобразования выравнивается по левому краю
  int space;  //Если не указан модификатор '+', то перед положительными будет
              //выводиться пробел.
  int null;   //ширина заполняется нолями
  int hashtag;    //
  int width;      //ширина
  int point;      //флаг точки
  int accuracy;   //точность
  int normalize;  //степень числв

} flags;

int s21_sprintf(char *str, const char *format, ...);
const char *parser_main(const char *format, flags *flg, va_list arguments);
void parser_spec(const char *format, flags *flg);
char *output_spec(flags *flg, char *str, va_list arguments, char *first);
int size_of_argument_int(flags *flg, long long int a);
int size_of_argument_s(flags *flg, char *b);
int size_of_argument_c(flags *flg);
int size_of_argument_float(flags *flg, long double c, long double acc);
int size_of_16x(flags *flg, unsigned long long int a);
int size_of_e(flags *flg, long double g);
int size_of_nan_inf(flags *flg, long double c);
char *add_in_str_float(flags *flg, char *str, va_list arguments);
char *put_in_str_float1(flags *flg, char *str, long double c);
char *put_in_str_float2(flags *flg, char *str, long long int c_int,
                        long long int acc_int, int size, long double c,
                        char *arr);
char *add_minus_for_float_p_x_o_e(flags *flg, char *arr, int size);
char *add_in_str_s(flags *flg, char *str, va_list arguments);
char *add_in_str_null(flags *flg, char *str);
char *add_in_str_c(flags *flg, char *str, va_list arguments);
char *add_in_str_d_u(flags *flg, char *str, va_list arguments);
char *add_flags_d_u(char *arr, flags *flg, long long int a, int cp_size,
                    int size);
char *add_in_str_percent(char *str);
char *add_in_str_p(flags *flg, char *str, va_list arguments);
char *add_in_str_nil(flags *flg, char *str);
char *add_in_str_x(flags *flg, char *str, va_list arguments);
char *add_in_str_x_flags(flags *flg, char *arr, int total, int size);
char *add_in_str_o(flags *flg, char *str, va_list arguments);
char *add_in_str_o_flags(flags *flg, char *arr, int total, int size,
                         unsigned long long int f);
char *add_in_str_e(flags *flg, char *str, va_list arguments);
char *put_in_str_e_g(flags *flg, char *str, long double g);
char *add_in_str_nan_inf(flags *flg, char *str, long double c);
void normilize(long double *a, flags *flg);
char *add_in_str_n(char *str, va_list arguments, char *first);

#endif
