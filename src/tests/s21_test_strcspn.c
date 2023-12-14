#include "../include_tests/s21_tests.h"

START_TEST(normal) {
    char s1[] = "0123456789";
    char s2[] = "6789";

    ck_assert_int_eq(s21_strcspn(s2, s1), strcspn(s2,s1));

}
END_TEST

Suite *suite_strcspn(void) {
    Suite *s = suite_create("suite_strcspn");
    TCase *tc = tcase_create("strcspn_tc");

    tcase_and_test(tc, normal);


    suite_add_tcase(s, tc);
    return s;
}