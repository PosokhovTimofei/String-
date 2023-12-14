#ifndef S21_INCLUDE_TESTS
#define S21_INCLUDE_TESTS

#include <stdio.h>
#include <string.h>
#include <check.h>
#include "../s21_string.h"

Suite *suite_memcet(void);
Suite *suite_strncat(void);
Suite *suite_strspn(void);
Suite *suite_strcspn(void);
Suite *suite_strtok(void);

void run_tests(void);
void run_testcase(Suite *testcase);

#endif // S21_INCLUDE_TESTS