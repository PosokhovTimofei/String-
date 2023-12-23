#include <stdio.h>
#include "s21_string.h"
#include <stdarg.h>
#include <stdlib.h>

const char* parser(const char* format, flags* flg){
    while(*format){                             //сначала смотрим наличие флагов
        if (*format == '+')
            flg->plus = 1;
        else if (*format == '-')
            flg->minus = 1;
        else if (*format == ' ')
            flg->space = 1;
        else 
            break;
        format++;
    }
    if(flg->plus == 1)                          // если есть пллюс, пробел не считаем
        flg->space = 0;                         //
    while(*format){                             // проверяем ширину
        if (*format > 47 && *format < 58)
            flg->width = flg->width*10 + *format - 48;
        else
            break;
        format++;
    }
    if(*format == '.'){                         // точность
        flg->point = 1;
        format++;
        while(*format){
            if (*format > 47 && *format < 58)
                flg->accuracy = flg->accuracy*10 + *format - 48;
            else
                break;
            format++;
        }
    }
    if(*format == 'h'){
        flg->h = 1;
        format++;
    } else if(*format == 'l'){
        flg->l = 1;
        format++;
    }
    if(*format == 'c'){                        // спецификаторы
        flg->c = 1;
    } else if(*format == 'd'){
        flg->d = 1;
    } else if(*format == 'f'){ 
        flg->f = 1;
    } else if(*format == 's'){
        flg->s = 1;
    } else if(*format == 'u'){
        flg->u = 1;
    }
    return format;
}

int s21_sprintf(char*str, const char* format, ...){
    va_list arguments;
    va_start(arguments, format);
    char* first = str;
    while(*format){
        if (*format == '%'){
            format++;
            flags flg = {0};
            format = parser(format, &flg);
            printf("accuracy: %d\n", flg.accuracy);
            str = output_spec(&flg, str,arguments);
            //printf("str: %c\n", *(str-1));
            //printf("format: %c\n", *format);
        }
        else{
            //printf("format2: %c\n", *format);
            *str = *format;
            str++;
        }
        format++;
    }
    *str = '\0';
    va_end(arguments);
    return str - first;
}

char* output_spec(flags* flg, char* str, va_list arguments){
    if(flg->d == 1 || flg->u == 1){
        str = add_in_str_d_u(flg, str, arguments);
    }
    if(flg->c == 1 || flg->s == 1){
        str = add_in_str_s_c(flg, str, arguments);
    }
    return str;
}

int size_of_argument_int(flags* flg, long int a){
    int rezult = 0;
    long int cp_a = a;
    if(cp_a < 0)
        cp_a = -cp_a;
    while(cp_a > 0){
        cp_a /= 10;
        rezult++;
    }
    if(a == 0 && rezult == 0)
        rezult++;
    if (flg->plus == 1 || flg->space == 1 || a < 0)
        rezult++;
    if(flg->width > rezult)
        rezult = flg->width;
    if(flg->accuracy >= rezult){
        rezult = flg->accuracy;
        if (flg->plus == 1 || flg->space == 1 || a < 0)
        rezult++;
    }
    return rezult;
}

int size_of_argument_c_s(flags* flg, char* b){
    int rezult = 0;
    if (s21_strlen(b) < (size_t)flg->width)                 /////////////////////////
        rezult = flg->width;
    else
        rezult = s21_strlen(b);                     /////////////////////////
    return rezult;
}

char* add_in_str_s_c(flags* flg, char* str, va_list arguments){
    char* b;
    b = (char*)malloc(sizeof(char));
    if(flg->c == 1){
        *b = (char)va_arg(arguments, int);
        b[1] = '\0';
    }
    if(flg->s == 1){
        free(b);
        b = (char*)va_arg(arguments, char*);
    }
    int size_array = size_of_argument_c_s(flg, b);
    char* array = (char*)malloc(sizeof(char)*size_array);
    int total = 0;
    for(int i = 0; i < size_array; i++){
        if(flg->minus == 1){
            if(b[total] != '\0'){
                array[i] = b[total];
                total++;
            }
            else{
                array[i] = ' ';
            }
        }
        else{
            if(i < (int)(size_array - s21_strlen(b))){              /////////////////////////////
                array[i] = ' ';
            }
            else{
                array[i] = b[total];
                total++;
            }
        }
    }
    if(flg->c == 1)
        free(b);
    array[size_array] = '\0';
    for(int i = 0; i < size_array; i++){
        *str = array[i];
        str++;
    }
    free(array);
    return str;
}

char* add_in_str_d_u(flags* flg, char* str, va_list arguments){
    long int a = 0;
    if(flg->l == 1 && flg->d == 1){
        a = (long int)va_arg(arguments, long int);
    }
    else if(flg->h == 1){
        if (flg->d == 1)
            a = (short)va_arg(arguments, int);
        else
            a = (short unsigned)va_arg(arguments, unsigned);
    }
    else{
        if (flg->d == 1)
            a = (int)va_arg(arguments, int);
        else
            a = (unsigned int)va_arg(arguments, unsigned);
    }
    int size = size_of_argument_int(flg, a);
    printf("size %d\n",size);
    int cp_size = size;
    char * arr = (char*)malloc(size*sizeof(char));
    long int cp_a2 = a;
    if(cp_a2 < 0)
        cp_a2 = -cp_a2;
    if (cp_a2 != 0){
        while(cp_a2 > 0){
            arr[cp_size-1] = cp_a2%10 + 48;
            cp_a2 /= 10;
            cp_size -= 1;
        }
    }
    else{
        arr[cp_size - 1] = a + 48;
        cp_size -= 1;
    }
    if (flg->accuracy > size - cp_size){
        int diff = flg->accuracy - (size - cp_size);
        for(int i = 0; i < diff; i++){
            arr[cp_size-1] = '0';
            cp_size--;
        }
    }
    if (a < 0){
        arr[cp_size - 1] = '-';
        cp_size -= 1;
    }
    arr[size] = '\0';
    arr = add_flags_d_u(arr, flg, a, cp_size);
    for(int i = 0; i < size; i++){
        *str = arr[i];
        str++;
    }
    free(arr);
    return str;
}

char* add_flags_d_u(char* arr, flags* flg, long int a, int cp_size){
    if(flg->plus == 1 && a >= 0){
        arr[cp_size - 1] = '+';
        cp_size -= 1;
    }
    if(flg->space == 1 && a >= 0){
        arr[cp_size - 1] = ' ';
        cp_size -= 1;
    }
    if(flg->width != 0 && cp_size > 0){
        for(int i = cp_size-1; i >= 0; i--){
            arr[i] = ' ';
        }
    }
    if(flg->minus == 1){
        int size = s21_strlen(arr);
        char* cp_arr = (char*)malloc(sizeof(char)*size);
        s21_strncpy(cp_arr, arr, size);
        int total = 0;
        for(int i = 0; i < size; i++){
            if(cp_arr[i] == ' ' && cp_arr[i+1] == ' ' && flg->space == 1)
                arr[size - i - 1] = cp_arr[i];
            else if(cp_arr[i] == ' ' && flg->space != 1)
                arr[size - i - 1] = cp_arr[i];
            else{
                arr[total] = cp_arr[i];
                total++;
            }
        }
        free(cp_arr);
    }
    return arr;
}
