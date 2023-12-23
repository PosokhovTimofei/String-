#include "s21_tests.h"

START_TEST(string_test) {
    char res[] = "string";
    char expected[] = "string";
    char replace = 'a';
    s21_size_t n_byte = 5;

    s21_memset(res, replace, n_byte);
    memset(expected, replace, n_byte);
    ck_assert_str_eq(res, expected);
}
END_TEST

Suite *suite_memcet(void) {
    Suite *s = suite_create("suite_memset");
    TCase *tc = tcase_create("memset_tc");
    tcase_add_test(tc, string_test);

    suite_add_tcase(s, tc);
    return s;
}