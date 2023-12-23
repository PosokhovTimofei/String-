#include "s21_tests.h"

START_TEST(strspn1) {
    char s1[] = "0123456789";
    char s2[] = "6789";

    ck_assert_int_eq(s21_strspn(s1,s2), strspn(s1,s2));
} 
END_TEST

Suite *suite_strspn(void) {
    Suite *s = suite_create("suite_strspn");
    TCase *tc = tcase_create("strspn_tc");

    tcase_add_test(tc, strspn1);


    suite_add_tcase(s, tc);
    return s;
}