#include "s21_tests.h"

static void s21_check_order(s21_decimal a, s21_decimal b, int order) {
  ck_assert_int_eq(s21_is_less(a, b), order < 0);
  ck_assert_int_eq(s21_is_less_or_equal(a, b), order <= 0);
  ck_assert_int_eq(s21_is_greater(a, b), order > 0);
  ck_assert_int_eq(s21_is_greater_or_equal(a, b), order >= 0);
  ck_assert_int_eq(s21_is_equal(a, b), order == 0);
  ck_assert_int_eq(s21_is_not_equal(a, b), order != 0);
}

static void s21_check_pair(s21_decimal a, s21_decimal b, int order) {
  s21_check_order(a, b, order);
  s21_check_order(b, a, -order);
}

START_TEST(s21_compare_signs_and_zero) {
  s21_decimal zero = {{0}};
  s21_decimal negative_zero = {{0, 0, 0, s21_decimal_flags(28, 1)}};
  s21_decimal tiny = {{1, 0, 0, s21_decimal_flags(28, 0)}};
  s21_decimal negative_tiny = {{1, 0, 0, s21_decimal_flags(28, 1)}};

  s21_check_pair(zero, negative_zero, 0);
  s21_check_pair(negative_zero, tiny, -1);
  s21_check_pair(zero, negative_tiny, 1);
  s21_check_pair(negative_tiny, tiny, -1);
}
END_TEST

START_TEST(s21_compare_different_scales) {
  s21_decimal one = {{1, 0, 0, 0}};
  // 10^28 and 10^28 + 1 at scale 28.
  s21_decimal one_scaled = {
      {0x10000000u, 0x3e250261u, 0x204fce5eu, s21_decimal_flags(28, 0)}};
  s21_decimal above_one = one_scaled;
  above_one.bits[0]++;

  s21_check_pair(one, one_scaled, 0);
  s21_check_pair(one, above_one, -1);
  one.bits[3] = s21_decimal_flags(0, 1);
  one_scaled.bits[3] = s21_decimal_flags(28, 1);
  above_one.bits[3] = s21_decimal_flags(28, 1);
  s21_check_pair(one, one_scaled, 0);
  s21_check_pair(one, above_one, 1);
}
END_TEST

START_TEST(s21_compare_full_precision) {
  s21_decimal max = {{UINT32_MAX, UINT32_MAX, UINT32_MAX, 0}};
  s21_decimal below_max = max;
  below_max.bits[0]--;
  s21_decimal scaled_max = max;
  scaled_max.bits[3] = s21_decimal_flags(28, 0);
  s21_decimal last_low_word = {{UINT32_MAX, 0, 0, 0}};
  s21_decimal first_middle_word = {{0, 1, 0, 0}};
  s21_decimal last_middle_word = {{UINT32_MAX, UINT32_MAX, 0, 0}};
  s21_decimal first_high_word = {{0, 0, 1, 0}};

  s21_check_pair(max, max, 0);
  s21_check_pair(max, below_max, 1);
  s21_check_pair(max, scaled_max, 1);
  s21_check_pair(last_low_word, first_middle_word, -1);
  s21_check_pair(last_middle_word, first_high_word, -1);
}
END_TEST

Suite* s21_compare_suite(void) {
  Suite* suite = suite_create("s21_compare");
  TCase* cases = tcase_create("ordering");
  tcase_add_test(cases, s21_compare_signs_and_zero);
  tcase_add_test(cases, s21_compare_different_scales);
  tcase_add_test(cases, s21_compare_full_precision);
  suite_add_tcase(suite, cases);
  return suite;
}
