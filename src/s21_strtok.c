#include "s21_string.h"

// char *s21_strtok(char *str, const char *delim) {
//     static int next_null, tok;
//     static s21_size_t ind;
//     static char *max_ptr;
//     static char *addr;

//     char *res = s21_NULL;

//     if(str) {
//         tok = 1;
//         ind = 0, next_null = 0;
//         addr = str + s21_strspn(str, delim);
//         max_ptr = str + s21_strlen(str);
//     }

//     if (!(addr >= max_ptr || next_null)) {
//         int non_delim = 1;
//         for(int i = 0; addr[i]; i++) {
//             s21_size_t step = s21_strspn(addr + i, delim);
//             if (step) {
//                 non_delim = 0;
//                 for(s21_size_t j = 1; j < i + step; j++) addr[j] = '\0';

//                 ind = step + i;
//                 break;
//             }
//         }

//         if (tok == 1 && non_delim) next_null = 1;

//         res = addr;
//         addr += ind;
//     }
//     tok++;
//     return res;
// }

char *olds;

char *s21_strtok(char *str, const char *delim) {
  char *token = s21_NULL;
  if (str == s21_NULL)
    str = olds;

  /* Scan leading delimiters.  */
  str += s21_strspn(str, delim); // handles possible trailing delims
  if (*str == '\0') {
    olds = str;
    return s21_NULL;
  }

  /* Find the end of the token.  */
  token = str;
  str = s21_strpbrk(token, delim);
  if (str == s21_NULL) {
    /* This token finishes the string.  */
    olds = s21_memchr(token, '\0', 1024);
  } else {
    /* Terminate the token and make OLDS point past it.  */
    *str = '\0';
    olds = str + 1;
  }
  return token;
}