#include "s21_string.h"

void skipWhitespace(const char **str) {
  while (isspace(**str)) {
    (*str)++;
  }
}

int parse_sign(const char **str) {
  int sign = 1;

  if (**str == '-') {
    sign = -1;
    (*str)++;
  } else if (**str == '+') {
    (*str)++;
  }

  return sign;
}

int parse_string(const char **str, va_list *args) {
  char *arg = va_arg(*args, char *);
  while (**str != ' ' && **str != '\t' && **str != '\0') {
    *arg++ = **str;
    (*str)++;
  }
  *arg = '\0';
  return 1;
}

int parse_int(const char **str, va_list *args) {
  int *arg = va_arg(*args, int *);

  // Пропустить пробелы
  skipWhitespace(str);

  // Проверить на наличие знака
  int sign = parse_sign(str);

  // Если следующий символ не цифра, возвращаем 0
  if (!isdigit(**str)) {
    return 0;
  }

  // Читаем цифры и формируем число
  *arg = 0;
  while (isdigit(**str)) {
    *arg = *arg * 10 + (**str - '0');
    (*str)++;
  }

  // Применяем знак к числу
  *arg *= sign;

  return 1;
}

int parse_char(const char **str, va_list *args) {
  char *arg = va_arg(*args, char *);
  if (**str != '\0') {
    *arg = **str;
    (*str)++;
    return 1;
  }
  return 0;
}

int parse_int_i(const char **str, va_list *args) {
  int base = 10;
  int *arg = va_arg(*args, int *);

  skipWhitespace(str);

  int sign = parse_sign(str);

  // Определить систему счисления
  if (**str == '0') {
    (*str)++;
    if (**str == 'x' || **str == 'X') {
      base = 16;
      (*str)++;
    } else {
      base = 8;
    }
  }

  if (!isdigit(**str)) {
    return 0;
  }

  // Читаем цифры и формируем число
  *arg = 0;
  while (isdigit(**str) && (**str - '0') < base) {
    *arg = *arg * base + (**str - '0');
    (*str)++;
  }

  // Применяем знак к числу
  *arg *= sign;

  return 1;
}

int parse_double_e(const char **str, va_list *args) {
  double *arg = va_arg(*args, double *);

  skipWhitespace(str);

  int sign = parse_sign(str);

  if (!isdigit(**str)) {
    return 0;
  }

  // Читаем цифры до точки
  *arg = 0.0;
  while (isdigit(**str)) {
    *arg = *arg * 10.0 + (**str - '0');
    (*str)++;
  }

  // Читаем цифры после точки
  if (**str == '.') {
    (*str)++;
    double frac = 0.0;
    double div = 1.0;
    while (isdigit(**str)) {
      frac = frac * 10.0 + (**str - '0');
      div *= 10.0;
      (*str)++;
    }
    *arg += frac / div;
  }

  // Читаем порядок
  if (**str == 'e' || **str == 'E') {
    (*str)++;
    int exp_sign = 1;
    if (**str == '-') {
      exp_sign = -1;
      (*str)++;
    } else if (**str == '+') {
      (*str)++;
    }
    int exp = 0;
    while (isdigit(**str)) {
      exp = exp * 10 + (**str - '0');
      (*str)++;
    }
    *arg *= pow(10.0, exp_sign * exp);
  }

  *arg *= sign;

  return 1;
}

int parse_double_f(const char **str, va_list *args) {
  double *arg = va_arg(*args, double *);

  skipWhitespace(str);

  int sign = parse_sign(str);

  if (!isdigit(**str)) {
    return 0;
  }

  // Читаем цифры до точки
  *arg = 0.0;
  while (isdigit(**str)) {
    *arg = *arg * 10.0 + (**str - '0');
    (*str)++;
  }

  // Читаем цифры после точки
  if (**str == '.') {
    (*str)++;
    double frac = 0.0;
    double div = 1.0;
    while (isdigit(**str)) {
      frac = frac * 10.0 + (**str - '0');
      div *= 10.0;
      (*str)++;
    }
    *arg += frac / div;
  }

  *arg *= sign;

  return 1;
}

int parse_double_g(const char **str, va_list *args) {
  // Проверяем, есть ли символ 'e' или 'E' в строке
  const char *s = *str;
  while (*s != '\0' && *s != 'e' && *s != 'E') {
    s++;
  }

  if (*s == 'e' || *s == 'E') {
    return parse_double_e(str, args);
  } else {
    return parse_double_f(str, args);
  }
}

int parse_int_o(const char **str, va_list *args) {
  int base = 8;  // Восьмеричная система
  int *arg = va_arg(*args, int *);

  skipWhitespace(str);

  int sign = parse_sign(str);

  // Если следующий символ не цифра, возвращаем 0
  if (!isdigit(**str) || (**str - '0') >= base) {
    return 0;
  }

  // Читаем цифры и формируем число
  *arg = 0;
  while (isdigit(**str) && (**str - '0') < base) {
    *arg = *arg * base + (**str - '0');
    (*str)++;
  }

  *arg *= sign;

  return 1;
}

int parse_unsigned_int(const char **str, va_list *args) {
  unsigned int *arg = va_arg(*args, unsigned int *);

  skipWhitespace(str);

  if (!isdigit(**str)) {
    return 0;
  }

  // Читаем цифры и формируем число
  *arg = 0;
  while (isdigit(**str)) {
    *arg = *arg * 10 + (**str - '0');
    (*str)++;
  }

  return 1;
}

int parse_hex(const char **str, va_list *args) {
  int *arg = va_arg(*args, int *);
  int base = 16;

  skipWhitespace(str);

  if (!isxdigit(**str)) {
    return 0;
  }

  // Читаем цифры и формируем число
  *arg = 0;
  while (isxdigit(**str)) {
    *arg = *arg * base +
           (**str -
            (isdigit(**str) ? '0' : (isupper(**str) ? 'A' - 10 : 'a' - 10)));
    (*str)++;
  }

  return 1;
}

int parse_pointer(const char **str, va_list *args) {
  void **arg = va_arg(*args, void **);
  unsigned long long address = 0;
  const char *s = *str;

  // Пропустить префикс "0x" или "0X"
  if (*s++ != '0' || tolower(*s++) != 'x') {
    return 0;
  }

  // Читаем цифры и формируем адрес
  while (1) {
    char c = tolower(*s++);
    if (c >= '0' && c <= '9') {
      address = address * 16 + c - '0';
    } else if (c >= 'a' && c <= 'f') {
      address = address * 16 + 10 + c - 'a';
    } else {
      break;
    }
  }

  // Сохраняем адрес в переменную
  *arg = (void *)address;

  // Обновляем исходную строку
  *str = s - 1;

  return 1;
}

int handle_percent_specifier(const char **str) {
  skipWhitespace(str);

  // Проверить наличие символа %
  if (**str == '%') {
    (*str)++;
    return 1;
  }

  return 0;
}

int parse_specifier(const char specifier, const char **str, va_list *args) {
  switch (specifier) {
    case 'd':

      return parse_int(str, args);
    case 's':
      return parse_string(str, args);
    case 'c':
      return parse_char(str, args);
    case 'i':
      return parse_int_i(str, args);
    case 'e':
    case 'E':
      return parse_double_e(str, args);
    case 'f':
      return parse_double_f(str, args);
    case 'g':
      return parse_double_g(str, args);
    case 'G':
      return parse_double_g(str, args);
    case 'o':
      return parse_int_o(str, args);
    case 'u':
      return parse_unsigned_int(str, args);
    case 'x':
    case 'X':
      return parse_hex(str, args);
    case 'p':
      return parse_pointer(str, args);
    case '%':
      return handle_percent_specifier(str);

    default:
      return 0;
  }
}

int s21_sscanf(const char *str, const char *format, ...) {
  va_list args;
  va_start(args, format);

  int num_matched = 0;

  while (*format != '\0') {
    if (*format == ' ' || *format == '\t') {
      format++;
      continue;
    }

    if (*format == '%' && *(format + 1) != '%') {
      char specifier = *(format + 1);
      num_matched += parse_specifier(specifier, &str, &args);
      format += 2;
    } else {
      if (*format == *str) {
        format++;
        str++;
      } else {
        break;
      }
    }

    while (isspace(*str)) {
      str++;
    }
  }

  va_end(args);

  return num_matched;
}