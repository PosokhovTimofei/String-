#include "s21_tests.h"

START_TEST(strerror1) {
    for(int i = -1000; i < 150; i++) {
        char *got = s21_strerror(i);
        char *expected = strerror(i);

        ck_assert_str_eq(got, expected);
    }

} END_TEST

START_TEST(strerror2) {
    char *ngot = s21_strerror(-1);
    char *nexpected = strerror(-1);

    ck_assert_str_eq(ngot, nexpected);

} END_TEST

Suite *suite_strerror(void) {
    Suite *s;
    TCase *tc;
    s = suite_create("suite_strerror");
    tc = tcase_create("strerror_tc");

    tcase_add_test(tc, strerror1);
    tcase_add_test(tc, strerror2);

    suite_add_tcase(s, tc);
    return s;
}