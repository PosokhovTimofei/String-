#ifndef S21_INCLUDE_TESTS
#define S21_INCLUDE_TESTS

#include <stdio.h>
#include <string.h>
#include <check.h>
#include "../s21_string.h"

Suite *suite_memcet(void);

void run_tests(void);
void run_testcase(Suite *testcase);

#endif // S21_INCLUDE_TESTS