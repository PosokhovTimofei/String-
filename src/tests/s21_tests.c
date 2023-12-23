#include "s21_tests.h"

START_TEST(strtok1) {
char str1[] = "TheSame+S21 Apchi//HAHA HA";
char str2[] = "TheSame+S21 Apchi//HAHA HA";
const char delims[] = "+";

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

START_TEST(strspn1) {
    char s1[] = "0123456789";
    char s2[] = "6789";

    ck_assert_int_eq(s21_strspn(s1,s2), strspn(s1,s2));
} 
END_TEST


START_TEST(strncat1) {
  char str1[25] = "TEST";
  char str2[8] = "strncat";
  char str3[35] = "function";
  char str4[1] = "";
  char str5[30] = "amogus";

  s21_strncat(str1, str2, 3);
  ck_assert_msg(!memcmp(str1, "TESTstr", 8), "1st strncat test failed");

  s21_strncat(str1, str4, 3);
  ck_assert_msg(!memcmp(str1, "TESTstr", 8), "2nd strncat test failed");

  s21_strncat(str2, str4, 1);
  ck_assert_msg(!memcmp(str2, "strncat", 8), "3rd strncat test failed");

  s21_strncat(str5, str3, 3);
  ck_assert_msg(!memcmp(str5, "amogusfun", 10), "4rth strncat test failed");
}
END_TEST



// START_TEST(strerror1) {
//     for(int i = -1000; i < 150; i++) {
//         char *got = s21_strerror(i);
//         char *expected = strerror(i);

//         ck_assert_str_eq(got, expected);
//     }

// } END_TEST
START_TEST(strerror1) {
  char *str1 = s21_strerror(20);
  char *str2 = strerror(20);
  ck_assert_str_eq(str1, str2);

  char *str3 = s21_strerror(12);
  char *str4 = strerror(12);
  ck_assert_str_eq(str3, str4);

  char *str5 = s21_strerror(1337);
  char *str6 = strerror(1337);
  ck_assert_str_eq(str5, str6);

  char *str7 = s21_strerror(1);
  char *str8 = strerror(1);
  ck_assert_str_eq(str7, str8);

  char *str9 = s21_strerror(25);
  char *str10 = strerror(25);
  ck_assert_str_eq(str9, str10);
}
END_TEST

START_TEST(strerror2) {
    char *ngot = s21_strerror(-1);
    char *nexpected = strerror(-1);

    ck_assert_str_eq(ngot, nexpected);

} END_TEST


START_TEST(strcspn1) {
    char s1[] = "0123456789";
    char s2[] = "6789";

    ck_assert_int_eq(s21_strcspn(s1, s2), strcspn(s1,s2));

}
END_TEST


START_TEST(memset1) {
    char res[] = "string";
    char expected[] = "string";
    char replace = 'a';
    s21_size_t n_byte = 5;

    s21_memset(res, replace, n_byte);
    memset(expected, replace, n_byte);
    ck_assert_str_eq(res, expected);
}
END_TEST


Suite *s21suite_tests(void) {
    Suite *s = suite_create("suite s21_string");
    TCase *tc = tcase_create("s21_string case");

    tcase_add_test(tc, strtok1);
    tcase_add_test(tc, strspn1);
    tcase_add_test(tc, strspn1);
    tcase_add_test(tc, strncat1);
    tcase_add_test(tc, strerror1);
    tcase_add_test(tc, strerror2);
    tcase_add_test(tc, strcspn1);
    tcase_add_test(tc, memset1);
    

    suite_add_tcase(s,tc);
    return s;
 }



int main(void) {
    
    setlocale(LC_ALL, "");
    setlocale(LC_NUMERIC, "C");
    int numb_fail;
    Suite *s = s21suite_tests();
    SRunner *sr = srunner_create(s);

    for (int repeats = 0; repeats < 1; repeats ++) srunner_run_all(sr, CK_NORMAL);
    numb_fail = srunner_ntests_failed(sr);
    srunner_free(sr);
    return numb_fail ? EXIT_FAILURE : EXIT_SUCCESS;
}
