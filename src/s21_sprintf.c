#include "s21_string.h"
const char *parser_main(const char *format, flags *flg, va_list arguments) {
  while (*format) { //сначала смотрим наличие флагов
    if (*format == '+')
      flg->plus = 1;
    else if (*format == '-')
      flg->minus = 1;
    else if (*format == ' ')
      flg->space = 1;
    else if (*format == '0')
      flg->null = 1;
    else if (*format == '#')
      flg->hashtag = 1;
    else
      break;
    format++;
  }
  if (flg->minus == 1)
    flg->null = 0;
  if (flg->plus == 1)
    flg->space = 0; // если есть пллюс, пробел не считаем
  if (*format == '*') {
    flg->width = (int)va_arg(arguments, int);
    if (flg->width < 0) {
      flg->width *= -1;
      flg->minus = 1;
    }
    format++;
  }
  while (*format) { // проверяем ширину
    if (*format > 47 && *format < 58)
      flg->width = flg->width * 10 + *format - 48;
    else
      break;
    format++;
  }
  if (*format == '.') { // точность
    flg->point = 1;
    format++;
    if (*format == '*') {
      flg->accuracy = (int)va_arg(arguments, int);
      format++;
    } else {
      while (*format) {
        if (*format > 47 && *format < 58)
          flg->accuracy = flg->accuracy * 10 + *format - 48;
        else
          break;
        format++;
      }
    }
  }
  if (*format == 'h') {
    flg->h = 1;
    format++;
  } else if (*format == 'l') {
    flg->l = 1;
    format++;
  } else if (*format == 'L') {
    flg->L = 1;
    format++;
  }
  parser_spec(format, flg);
  return format;
}
void parser_spec(const char *format, flags *flg) {
  if (*format == 'c') { // спецификаторы
    flg->c = 1;
  } else if (*format == 'd') {
    flg->d = 1;
  } else if (*format == 'f') {
    flg->f = 1;
  } else if (*format == 's') {
    flg->s = 1;
  } else if (*format == 'u') {
    flg->u = 1;
    flg->plus = 0;
    flg->space = 0;
  } else if (*format == '%') {
    flg->percent = 1;
  } else if (*format == 'i') {
    flg->i = 1;
  } else if (*format == 'e') {
    flg->e = 1;
  } else if (*format == 'E') {
    flg->E = 1;
  } else if (*format == 'g') {
    flg->g = 1;
  } else if (*format == 'G') {
    flg->G = 1;
  } else if (*format == 'o') {
    flg->o = 1;
    flg->plus = 0;
    flg->space = 0;
  } else if (*format == 'x') {
    flg->x = 1;
    flg->plus = 0;
    flg->space = 0;
  } else if (*format == 'X') {
    flg->X = 1;
    flg->plus = 0;
    flg->space = 0;
  } else if (*format == 'p') {
    flg->p = 1;
  } else if (*format == 'n') {
    flg->n = 1;
  }
}
int s21_sprintf(char *str, const char *format, ...) {
  va_list arguments;
  va_start(arguments, format);
  char *first = str;
  while (*format) {
    if (*format == '%') {
      format++;
      flags flg = {0};
      format = parser_main(format, &flg, arguments);
      str = output_spec(&flg, str, arguments, first);
    } else {
      *str = *format;
      str++;
    }
    format++;
  }
  *str = '\0';
  va_end(arguments);
  return str - first;
}
char *output_spec(flags *flg, char *str, va_list arguments, char *first) {
  if (flg->d == 1 || flg->u == 1 || flg->i == 1) {
    str = add_in_str_d_u(flg, str, arguments);
  }
  if (flg->s == 1) {
    str = add_in_str_s(flg, str, arguments);
  }
  if (flg->c == 1) {
    str = add_in_str_c(flg, str, arguments);
  }
  if (flg->f == 1) {
    str = add_in_str_float(flg, str, arguments);
  }
  if (flg->percent == 1) {
    str = add_in_str_percent(str);
  }
  if (flg->p == 1) {
    str = add_in_str_p(flg, str, arguments);
  }
  if (flg->x == 1 || flg->X == 1) {
    str = add_in_str_x(flg, str, arguments);
  }
  if (flg->o == 1) {
    str = add_in_str_o(flg, str, arguments);
  }
  if (flg->e || flg->E) {
    str = add_in_str_e(flg, str, arguments);
  }
  if (flg->n) {
    str = add_in_str_n(str, arguments, first);
  }
  return str;
}
int size_of_argument_int(flags *flg, long long int a) {
  int rezult = 0;
  long int cp_a = a;
  if (cp_a < 0)
    cp_a = -cp_a;
  while (cp_a > 0) {
    cp_a /= 10;
    rezult++;
  }
  if (a == 0 && rezult == 0 && flg->point == 0)
    rezult++;
  if (flg->plus == 1 || flg->space == 1 || a < 0)
    rezult++;
  if (flg->width > rezult)
    rezult = flg->width;
  if (flg->accuracy >= rezult) {
    rezult = flg->accuracy;
    if (flg->plus == 1 || flg->space == 1 || a < 0)
      rezult++;
  }
  return rezult;
}
int size_of_argument_s(flags *flg, char *b) {
  int rezult = 0;
  if (flg->point == 1) {
    if (flg->accuracy > (int)s21_strlen(b))
      rezult = s21_strlen(b);
    else
      rezult = flg->accuracy;
    if (flg->width > rezult)
      rezult = flg->width;
  } else {
    if (s21_strlen(b) < (size_t)flg->width) /////////////////////////
      rezult = flg->width;
    else
      rezult = s21_strlen(b); /////////////////////////
  }
  return rezult;
}
int size_of_argument_c(flags *flg) {
  int rezult = 1;
  if (flg->width > rezult)
    rezult = flg->width;
  return rezult;
}
int size_of_argument_float(flags *flg, long double c, long double acc) {
  int rezult = 0;
  long double pls = 1;
  if (flg->accuracy > 0) {
    for (int i = 0; i < flg->accuracy; i++) {
      acc *= 10;
      pls /= 10;
    }
    long double acc_of_acc = acc - (long long int)acc;
    if ((int)((acc_of_acc)*10) > 4) {
      if (c < 0)
        c -= pls;
      else
        c += pls;
    }
  }
  long long int c_int = (long long int)c;
  if (c < 0)
    c_int *= -1;
  if (flg->accuracy == 0) {
    if ((int)(acc * 10) > 4)
      c_int++;
  }
  while (c_int != 0) {
    c_int /= 10;
    rezult++;
  }
  if (c_int == 0 && rezult == 0)
    rezult++;
  if (flg->accuracy > 0)
    rezult += flg->accuracy + 1;
  if (flg->accuracy == 0 && flg->hashtag == 1)
    rezult++;
  if (flg->plus == 1 || flg->space == 1 || c < 0)
    rezult++;
  if (flg->width > rezult)
    rezult = flg->width;
  return rezult;
}
int size_of_16x(flags *flg, unsigned long long int a) {
  int rezult = 0;
  if (flg->p == 1) {
    rezult = 2;
  } else if (flg->p == 0 && flg->hashtag == 1 && a != 0) {
    rezult = 2;
  }
  while (a > 0) {
    a /= 16;
    rezult++;
  }
  if (a == 0 && rezult == 0 && flg->point == 0)
    rezult++;
  if ((flg->plus == 1 || flg->space == 1) && flg->p == 1)
    rezult++;
  if (flg->width > rezult)
    rezult = flg->width;
  if (flg->accuracy >= rezult) {
    rezult = flg->accuracy;
    if (flg->hashtag == 1 || flg->p == 1)
      rezult += 2;
  }
  return rezult;
}
int size_of_8o(flags *flg, unsigned long long int a) {
  int rezult = 0;
  if (flg->hashtag == 1)
    rezult = 1;
  while (a > 0) {
    a /= 8;
    rezult++;
  }
  if (a == 0 && rezult == 0 && flg->point == 0)
    rezult++;
  if (flg->width > rezult)
    rezult = flg->width;
  if (flg->accuracy >= rezult) {
    rezult = flg->accuracy;
  }
  return rezult;
}
int size_of_e(flags *flg, long double g) {
  if (flg->point == 0)
    flg->accuracy = 6;
  int rezult = 5;
  if (abs(flg->normalize) > 99)
    rezult++;
  if (flg->accuracy > 0)
    rezult += flg->accuracy + 1;
  if (flg->accuracy == 0 && flg->hashtag == 1)
    rezult++;
  if (flg->plus == 1 || flg->space == 1 || g < 0)
    rezult++;
  if (flg->width > rezult)
    rezult = flg->width;
  return rezult;
}
int size_of_nan_inf(flags *flg, long double c) {
  int rezult = 3;
  if (flg->plus == 1 || flg->space == 1 || signbit(c) > 0)
    rezult++;
  if (flg->width > rezult)
    rezult = flg->width;
  return rezult;
}
char *add_in_str_float(flags *flg, char *str, va_list arguments) {
  long double c;
  if (flg->L == 1)
    c = (long double)va_arg(arguments, long double);
  else
    c = (double)va_arg(arguments, double);
  if (flg->point == 0)
    flg->accuracy = 6;
  if (isnan(c) == 0 && isinf(c) == 0) {
    str = put_in_str_float1(flg, str, c);
  } else {
    str = add_in_str_nan_inf(flg, str, c);
  }
  return str;
}
char *put_in_str_float1(flags *flg, char *str, long double c) {
  long double cp_c = c;
  if (cp_c < 0)
    cp_c *= -1;
  long long int c_int = (long long int)cp_c;
  long double acc = (long double)(cp_c - c_int);
  int size = size_of_argument_float(flg, c, acc);
  for (int i = 0; i < flg->accuracy; i++)
    acc *= 10;
  if (flg->accuracy == 0 && (long long int)(acc * 10) > 4)
    c_int++;
  if (fmodl(fabsl(acc) * 10, 10.0) > 4)
    acc = roundl(acc);
  long long int check = 10;
  for (int i = 0; i < flg->accuracy - 1; i++)
    check *= 10;
  long long int acc_int = (long long int)acc;
  if (acc_int == check) {
    acc_int = 0;
    c_int++;
  }
  char *arr = (char *)malloc(size * sizeof(char));
  str = put_in_str_float2(flg, str, c_int, acc_int, size, c, arr);
  free(arr);
  return str;
}
char *put_in_str_float2(flags *flg, char *str, long long int c_int,
                        long long int acc_int, int size, long double c,
                        char *arr) {
  int cp_size = size;
  for (int i = 0; i < flg->accuracy; i++) {
    arr[cp_size - 1] = acc_int % 10 + 48;
    acc_int /= 10;
    cp_size--;
  }
  if (flg->accuracy > 0 || flg->hashtag == 1) {
    arr[cp_size - 1] = '.';
    cp_size--;
  }
  if (c_int != 0) {
    while (c_int != 0) {
      arr[cp_size - 1] = (c_int % 10) + 48;
      c_int /= 10;
      cp_size--;
    }
  } else {
    arr[cp_size - 1] = '0';
    cp_size--;
  }
  if (c < 0 && flg->null == 0) {
    arr[cp_size - 1] = '-';
    cp_size--;
  }
  if (flg->plus == 1 && c >= 0 && flg->null == 0) {
    arr[cp_size - 1] = '+';
    cp_size--;
  }
  if (flg->space == 1 && c >= 0 && flg->null == 0) {
    arr[cp_size - 1] = ' ';
    cp_size--;
  }
  for (int i = 0; i < cp_size; i++) {
    if (flg->null == 1 && flg->minus == 0) {
      if (flg->plus == 1 && i == 0 && c >= 0)
        arr[i] = '+';
      else if (flg->space == 1 && i == 0 && c >= 0)
        arr[i] = ' ';
      else if (c < 0 && i == 0)
        arr[i] = '-';
      else
        arr[i] = '0';
    } else
      arr[i] = ' ';
  }
  if (flg->minus == 1) {
    if (c < 0)
      flg->space = 0;
    arr = add_minus_for_float_p_x_o_e(flg, arr, size);
  }
  for (int i = 0; i < size; i++) {
    *str = arr[i];
    str++;
  }
  return str;
}
char *add_minus_for_float_p_x_o_e(flags *flg, char *arr, int size) {
  if (flg->e || flg->E)
    size += 4;
  char *cp_arr = (char *)malloc(sizeof(char) * size);
  s21_strncpy(cp_arr, arr,
              size); /////////////////////////////////////////////////////
  int total = 0;
  for (int i = 0; i < size; i++) {
    if (cp_arr[i] == ' ' && cp_arr[i + 1] == ' ' && flg->space == 1 &&
        flg->p == 0 && flg->o == 0 && flg->X == 0 && flg->x == 0)
      arr[size - i - 1] = cp_arr[i];
    else if (cp_arr[i] == ' ' && flg->space != 1) {
      arr[size - i - 1] = cp_arr[i];
    } else {
      arr[total] = cp_arr[i];
      total++;
    }
  }
  free(cp_arr);
  return arr;
}
char *add_in_str_s(flags *flg, char *str, va_list arguments) {
  char *b = (char *)va_arg(arguments, char *);
  if (b != s21_NULL) {
    int size_b;
    if (flg->point == 0)
      size_b = (int)s21_strlen(b); ///////////////////////////////
    else {
      if (flg->accuracy > (int)s21_strlen(b))
        size_b = s21_strlen(b);
      else
        size_b = flg->accuracy;
    }
    int size_array = size_of_argument_s(flg, b);
    char *array = (char *)malloc(sizeof(char) * size_array);
    int total = 0;
    for (int i = 0; i < size_array; i++) {
      if (flg->minus == 1) {
        if (total < size_b) {
          array[i] = b[total];
          total++;
        } else {
          array[i] = ' ';
        }
      } else {
        if (i < (int)(size_array - size_b)) {
          array[i] = ' ';
        } else {
          array[i] = b[total];
          total++;
        }
      }
    }
    for (int i = 0; i < size_array; i++) {
      *str = array[i];
      str++;
    }
    free(array);
  } else
    str = add_in_str_null(flg, str);
  return str;
}
char *add_in_str_null(flags *flg, char *str) {
  char *nul = "(null)";
  int size_array;
  if (flg->point == 1) {
    if (flg->accuracy > 6)
      size_array = 6;
    else
      size_array = 0;
    if (flg->width > size_array)
      size_array = flg->width;
  } else {
    if (6 < flg->width)
      size_array = flg->width;
    else
      size_array = 6;
  }
  char *array = (char *)malloc(sizeof(char) * size_array);
  int size_nul;
  if (flg->point == 0)
    size_nul = 6;
  else {
    if (flg->accuracy > 6)
      size_nul = 6;
    else
      size_nul = 0;
  }
  int total = 0;
  for (int i = 0; i < size_array; i++) {
    if (flg->minus == 1) {
      if (total < size_nul) {
        array[i] = nul[total];
        total++;
      } else
        array[i] = ' ';
    } else {
      if (i < (int)(size_array - size_nul))
        array[i] = ' ';
      else {
        array[i] = nul[total];
        total++;
      }
    }
  }
  for (int i = 0; i < size_array; i++) {
    *str = array[i];
    str++;
  }
  free(array);
  return str;
}
char *add_in_str_c(flags *flg, char *str, va_list arguments) {
  char b = (char)va_arg(arguments, int);
  int size = size_of_argument_c(flg);
  int total = size;
  char *arr = (char *)malloc(sizeof(char) * size);
  arr[total - 1] = b;
  total--;
  for (int i = 0; i < size; i++) {
    if (flg->minus == 1) {
      if (i == 0)
        arr[i] = b;
      else
        arr[i] = ' ';
    } else {
      if (i == size - 1)
        arr[i] = b;
      else
        arr[i] = ' ';
    }
  }
  for (int i = 0; i < size; i++) {
    *str = arr[i];
    str++;
  }
  free(arr);
  return str;
}
char *add_in_str_d_u(flags *flg, char *str, va_list arguments) {
  long long int a = 0;
  if (flg->l == 1) {
    if (flg->d == 1 || flg->i == 1)
      a = (long int)va_arg(arguments, long int);
    else
      a = (unsigned long int)va_arg(arguments, unsigned long int);
  } else if (flg->L == 1) {
    if (flg->d == 1 || flg->i == 1)
      a = (long long int)va_arg(arguments, long long int);
    else
      a = (unsigned long long int)va_arg(arguments, unsigned long long int);
  } else if (flg->h == 1) {
    if (flg->d == 1 || flg->i == 1)
      a = (short)va_arg(arguments, int);
    else
      a = (short unsigned)va_arg(arguments, unsigned);
  } else {
    if (flg->d == 1 || flg->i == 1)
      a = (int)va_arg(arguments, int);
    else
      a = (unsigned int)va_arg(arguments, unsigned);
  }
  int size = size_of_argument_int(flg, a);
  int cp_size = size;
  char *arr = (char *)malloc(size * sizeof(char));
  long long int cp_a2 = a;
  if (cp_a2 < 0)
    cp_a2 = -cp_a2;
  if (cp_a2 != 0) {
    while (cp_a2 > 0) {
      arr[cp_size - 1] = cp_a2 % 10 + 48;
      cp_a2 /= 10;
      cp_size -= 1;
    }
  } else {
    if (flg->point == 0) {
      arr[cp_size - 1] = a + 48;
      cp_size -= 1;
    }
  }
  if (flg->accuracy > size - cp_size) {
    int diff = flg->accuracy - (size - cp_size);
    for (int i = 0; i < diff; i++) {
      arr[cp_size - 1] = '0';
      cp_size--;
    }
  }
  if (a < 0) {
    if (flg->null == 0) {
      arr[cp_size - 1] = '-';
      cp_size -= 1;
    } else {
      if (cp_size == 1) {
        arr[cp_size - 1] = '-';
        cp_size -= 1;
      }
    }
  }
  arr = add_flags_d_u(arr, flg, a, cp_size, size);
  for (int i = 0; i < size; i++) {
    *str = arr[i];
    str++;
  }
  free(arr);
  return str;
}
char *add_flags_d_u(char *arr, flags *flg, long long int a, int cp_size,
                    int size) {
  if (flg->plus == 1 && a >= 0 && flg->null == 0) {
    arr[cp_size - 1] = '+';
    cp_size -= 1;
  }
  if (flg->space == 1 && a >= 0 && flg->null == 0) {
    arr[cp_size - 1] = ' ';
    cp_size -= 1;
  }
  if (flg->width != 0 && cp_size > 0) {
    for (int i = cp_size - 1; i >= 0; i--) {
      if (flg->null == 1) {
        if (flg->plus == 1 && i == 0 && a >= 0)
          arr[i] = '+';
        else if (flg->space == 1 && i == 0 && a >= 0)
          arr[i] = ' ';
        else if (flg->null == 1 && i == 0 && a < 0)
          arr[i] = '-';
        else
          arr[i] = '0';
      } else
        arr[i] = ' ';
    }
  }
  if (flg->minus == 1 && flg->null == 0) {
    char *cp_arr = (char *)malloc(sizeof(char) * size);
    s21_strncpy(cp_arr, arr, size);
    int total = 0;
    if (a < 0)
      flg->space = 0;
    for (int i = 0; i < size; i++) {
      if (cp_arr[i] == ' ' && cp_arr[i + 1] == ' ' && flg->space == 1)
        arr[size - i - 1] = cp_arr[i];
      else if (cp_arr[i] == ' ' && flg->space != 1)
        arr[size - i - 1] = cp_arr[i];
      else {
        arr[total] = cp_arr[i];
        total++;
      }
    }
    free(cp_arr);
  }
  return arr;
}
char *add_in_str_percent(char *str) {
  *str = '%';
  str++;
  return str;
}
char *add_in_str_p(flags *flg, char *str, va_list arguments) {
  unsigned long int d;
  d = (unsigned long int)va_arg(arguments, unsigned long int);
  if (d != 0) {
    int size = size_of_16x(flg, d);
    int total = size;
    char *arr = (char *)malloc(sizeof(char) * size);
    while (d > 0) {
      if (d % 16 < 10)
        arr[total - 1] = d % 16 + 48;
      else {
        if (d % 16 == 10)
          arr[total - 1] = 'a';
        else if (d % 16 == 11)
          arr[total - 1] = 'b';
        else if (d % 16 == 12)
          arr[total - 1] = 'c';
        else if (d % 16 == 13)
          arr[total - 1] = 'd';
        else if (d % 16 == 14)
          arr[total - 1] = 'e';
        else if (d % 16 == 15)
          arr[total - 1] = 'f';
      }
      d /= 16;
      total--;
    }
    if (flg->accuracy > size - total) {
      int diff = flg->accuracy - (size - total);
      for (int i = 0; i < diff; i++) {
        arr[total - 1] = '0';
        total--;
      }
    }
    arr[total - 1] = 'x';
    total--;
    arr[total - 1] = '0';
    total--;
    if (flg->plus == 1) {
      arr[total - 1] = '+';
      total--;
    }
    while (total > 0) {
      arr[total - 1] = ' ';
      total--;
    }
    if (flg->minus == 1)
      arr = add_minus_for_float_p_x_o_e(flg, arr, size);
    for (int i = 0; i < size; i++) {
      *str = arr[i];
      str++;
    }
    free(arr);
  } else
    str = add_in_str_nil(flg, str);
  return str;
}
char *add_in_str_nil(flags *flg, char *str) {
  flg->point = 0;
  char *nul = "(nil)";
  int size_array;
  if (5 < flg->width)
    size_array = flg->width;
  else
    size_array = 5;
  char *array = (char *)malloc(sizeof(char) * size_array);
  int size_nul = 5;
  int total = 0;
  for (int i = 0; i < size_array; i++) {
    if (flg->minus == 1) {
      if (total < size_nul) {
        array[i] = nul[total];
        total++;
      } else
        array[i] = ' ';
    } else {
      if (i < (int)(size_array - size_nul))
        array[i] = ' ';
      else {
        array[i] = nul[total];
        total++;
      }
    }
  }
  for (int i = 0; i < size_array; i++) {
    *str = array[i];
    str++;
  }
  free(array);
  return str;
}
char *add_in_str_x(flags *flg, char *str, va_list arguments) {
  long long unsigned int e;
  if (flg->l == 1)
    e = (unsigned long int)va_arg(arguments, unsigned long int);
  else if (flg->L == 1)
    e = (unsigned long long int)va_arg(arguments, unsigned long long int);
  else if (flg->h == 1)
    e = (unsigned short int)va_arg(arguments, unsigned int);
  else
    e = (unsigned int)va_arg(arguments, unsigned int);
  if (e == 0)
    flg->hashtag = 0;
  int size = size_of_16x(flg, e);
  int total = size;
  char *arr = (char *)malloc(sizeof(char) * size);
  if (e > 0) {
    while (e > 0) {
      if (e % 16 < 10)
        arr[total - 1] = e % 16 + 48;
      else {
        if (e % 16 == 10 && flg->x == 1)
          arr[total - 1] = 'a';
        else if (e % 16 == 11 && flg->x == 1)
          arr[total - 1] = 'b';
        else if (e % 16 == 12 && flg->x == 1)
          arr[total - 1] = 'c';
        else if (e % 16 == 13 && flg->x == 1)
          arr[total - 1] = 'd';
        else if (e % 16 == 14 && flg->x == 1)
          arr[total - 1] = 'e';
        else if (e % 16 == 15 && flg->x == 1)
          arr[total - 1] = 'f';
        else if (e % 16 == 10 && flg->X == 1)
          arr[total - 1] = 'A';
        else if (e % 16 == 11 && flg->X == 1)
          arr[total - 1] = 'B';
        else if (e % 16 == 12 && flg->X == 1)
          arr[total - 1] = 'C';
        else if (e % 16 == 13 && flg->X == 1)
          arr[total - 1] = 'D';
        else if (e % 16 == 14 && flg->X == 1)
          arr[total - 1] = 'E';
        else if (e % 16 == 15 && flg->X == 1)
          arr[total - 1] = 'F';
      }
      e /= 16;
      total--;
    }
  } else {
    if (flg->point == 0) {
      arr[total - 1] = '0';
      total--;
    }
  }
  if (flg->accuracy > size - total) {
    int diff = flg->accuracy - (size - total);
    for (int i = 0; i < diff; i++) {
      arr[total - 1] = '0';
      total--;
    }
  }
  arr = add_in_str_x_flags(flg, arr, total, size);
  for (int i = 0; i < size; i++) {
    *str = arr[i];
    str++;
  }
  free(arr);
  return str;
}
char *add_in_str_x_flags(flags *flg, char *arr, int total, int size) {
  if (flg->hashtag == 1 && flg->null == 0) {
    if (flg->X)
      arr[total - 1] = 'X';
    else
      arr[total - 1] = 'x';
    arr[total - 2] = '0';
    total -= 2;
  }
  while (total > 0) {
    if (flg->null == 1)
      arr[total - 1] = '0';
    else
      arr[total - 1] = ' ';
    total--;
  }
  if (flg->hashtag == 1 && flg->null == 1) {
    if (flg->X)
      arr[1] = 'X';
    else
      arr[1] = 'x';
    arr[0] = '0';
  }
  if (flg->minus == 1)
    arr = add_minus_for_float_p_x_o_e(flg, arr, size);
  return arr;
}
char *add_in_str_o(flags *flg, char *str, va_list arguments) {
  unsigned long long int f;
  if (flg->l == 1)
    f = (unsigned long int)va_arg(arguments, unsigned long int);
  else if (flg->L == 1)
    f = (unsigned long long int)va_arg(arguments, unsigned long long int);
  else if (flg->h == 1)
    f = (unsigned short int)va_arg(arguments, unsigned int);
  else
    f = (unsigned int)va_arg(arguments, unsigned int);
  unsigned long long int cp_f = f;
  int size = size_of_8o(flg, f);
  int total = size;
  char *arr = (char *)malloc(sizeof(char) * size);
  if (f > 0) {
    while (f > 0) {
      arr[total - 1] = f % 8 + 48;
      f /= 8;
      total--;
    }
  } else {
    if (flg->point == 0) {
      arr[total - 1] = '0';
      total--;
    }
  }
  if (flg->accuracy > size - total) {
    flg->hashtag = 0;
    int diff = flg->accuracy - (size - total);
    for (int i = 0; i < diff; i++) {
      arr[total - 1] = '0';
      total--;
    }
  }
  arr = add_in_str_o_flags(flg, arr, total, size, cp_f);
  for (int i = 0; i < size; i++) {
    *str = arr[i];
    str++;
  }
  free(arr);
  return str;
}
char *add_in_str_o_flags(flags *flg, char *arr, int total, int size,
                         unsigned long long int f) {
  if (flg->hashtag == 1 && f > 0) {
    arr[total - 1] = '0';
    total--;
  }
  while (total > 0) {
    if (flg->null == 1)
      arr[total - 1] = '0';
    else
      arr[total - 1] = ' ';
    total--;
  }
  if (flg->minus == 1)
    arr = add_minus_for_float_p_x_o_e(flg, arr, size);
  return arr;
}
char *add_in_str_e(flags *flg, char *str, va_list arguments) {
  long double g;
  if (flg->L == 1)
    g = (long double)va_arg(arguments, long double);
  else
    g = (double)va_arg(arguments, double);
  if (isnan(g) == 0 && isinf(g) == 0)
    str = put_in_str_e_g(flg, str, g);
  else
    str = add_in_str_nan_inf(flg, str, g);
  return str;
}
char *put_in_str_e_g(flags *flg, char *str, long double g) {
  long double cp_g = g;
  if (cp_g < 0)
    cp_g *= -1;
  normilize(&cp_g, flg);
  int size = size_of_e(flg, g);
  int total = size;
  long long int g_int = (long long int)cp_g;
  long double acc = (long double)(cp_g - g_int);
  for (int i = 0; i < flg->accuracy; i++)
    acc *= 10;
  if (flg->accuracy == 0 && (long long int)(acc * 10) > 4) {
    g_int++;
    if (g_int == 10) {
      g_int = 1;
      acc /= 10;
      if (flg->normalize < 0)
        flg->normalize--;
      else
        flg->normalize++;
    }
  }
  int count = 4;
  char *arr = (char *)malloc(sizeof(char) * size);
  arr[total - 1] = abs(flg->normalize) % 10 + 48;
  arr[total - 2] = (abs(flg->normalize) / 10) % 10 + 48;
  total -= 2;
  if (abs(flg->normalize) > 99) {
    arr[total - 1] = (abs(flg->normalize) / 100) % 10 + 48;
    total--;
    count = 5;
  }
  if (flg->normalize >= 0)
    arr[total - 1] = '+';
  else
    arr[total - 1] = '-';
  if (flg->E == 1 || flg->G == 1)
    arr[total - 2] = 'E';
  else
    arr[total - 2] = 'e';
  total -= 2;

  if (fmodl(fabsl(acc) * 10, 10.0) > 4)
    acc = roundl(acc);
  long long int check = 10;
  for (int i = 0; i < flg->accuracy - 1; i++)
    check *= 10;
  long long int acc_int = (long long int)acc;
  if (acc_int == check) {
    acc_int = 0;
    g_int++;
  }
  str = put_in_str_float2(flg, str, g_int, acc_int, total, g, arr);
  for (int i = count; i > 0; i--) {
    *str = arr[size - i];
    str++;
  }
  free(arr);
  return str;
}
char *add_in_str_nan_inf(flags *flg, char *str, long double c) {
  int size = size_of_nan_inf(flg, c);
  int total = size;
  char *arr = (char *)malloc(sizeof(char) * size);
  if (isnan(c)) {
    if (flg->E == 1) {
      arr[total - 1] = 'N';
      arr[total - 2] = 'A';
      arr[total - 3] = 'N';
    } else {
      arr[total - 1] = 'n';
      arr[total - 2] = 'a';
      arr[total - 3] = 'n';
    }
  } else {
    if (flg->E == 1) {
      arr[total - 1] = 'F';
      arr[total - 2] = 'N';
      arr[total - 3] = 'I';
    } else {
      arr[total - 1] = 'f';
      arr[total - 2] = 'n';
      arr[total - 3] = 'i';
    }
  }
  total -= 3;
  if (signbit(c) > 0) {
    arr[total - 1] = '-';
    total--;
  }
  if (flg->plus == 1 && signbit(c) == 0) {
    arr[total - 1] = '+';
    total--;
  }
  if (flg->space == 1 && signbit(c) == 0) {
    arr[total - 1] = ' ';
    total--;
  }
  for (int i = 0; i < total; i++) {
    arr[i] = ' ';
  }
  if (flg->minus == 1)
    arr = add_minus_for_float_p_x_o_e(flg, arr, size);
  for (int i = 0; i < size; i++) {
    *str = arr[i];
    str++;
  }
  free(arr);
  return str;
}
void normilize(long double *a, flags *flg) {
  if (*a >= 10.0) {
    while (*a > 10.0) {
      *a /= 10.0;
      flg->normalize++;
    }
  } else if (*a < 1.0 && *a) {
    while (*a < 1.0) {
      *a *= 10.0;
      flg->normalize--;
    }
  }
}
char *add_in_str_n(char *str, va_list arguments, char *first) {
  long int a = str - first;
  int *adress = (int *)va_arg(arguments, int *);
  *adress = a;
  return str;
}
