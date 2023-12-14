#include "../include_tests/s21_tests.h"

START_TEST(correct_token) {
char str1[] = "TheSame+S21 Apchi//HAHA HA";
char str2[] = "TheSame+S21 Apchi//HAHA HA";
const char delims[] = "+ //";

char *got = s21_strtok(str1, delims);
char *expected = strtok(str2, delims);

ck_assert_uint_eq(s21_strlen(got), s21_strlen(expected));
ck_assert_str_eq(got, expected);

while(got || expected) {
    got = s21_strtok(NULL, delims);
    expected = strtok(NULL, delims);

    if(got || expected) {
        ck_assert_str_eq(got, expected);
        ck_assert_uint_eq(s21_strlen(got), s21_strlen(expected));
    } else {
        ck_assert_ptr_null(got);
        ck_assert_ptr_null(expected);
    }
  }   

} END_TEST

Suite *suite_strtok(void) {
    Suite *s = suite_create("suite_strtok");
    TCase *tc = tcase_create("strtok_tc");

    tcase_and_test(tc, correct_token);


    suite_add_tcase(s,tc);
    return s;
 }