#include "../include_tests/s21_tests.h"

START_TEST(string) {
    char res[] = "0123456789";
    char expected[] = "0123456789";
    char src[] = "101112";

    s21_size_t n = 5;

    s21_strncat(res, src, n);
    strncat(expected, src, n);

}
END_TEST

Suite *suite_strncat(void) {
    Suite *s = suite_create("suite_strncat");
    TCase *tc = tcase_create("strncat_tc");
    tcase_add_test(tc, string);

    suite_add_tcase(s, tc);
    return s;
}