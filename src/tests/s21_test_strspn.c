#include "../include_tests/s21_tests.h"

START_TEST(normal) {
    char s1[] = "0123456789";
    char s2[] = "6789";

    ck_assert_int_eq(s21_strspn(s1,s2), strspn(s1,s2));
} 
END_TEST

Suite *suite_strspn(void) {
    Suite *s = suite_create("suite_strspn");
    TCase *tc = tcase_create("strspn_tc");

    tcase_and_test(tc, normal);


    suite_add_tcase(s, tc);
    return s;
}