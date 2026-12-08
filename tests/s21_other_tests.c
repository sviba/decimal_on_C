#include "s21_tests.h"

static void s21_check_integer_results(s21_decimal value, s21_decimal floored,
                                      s21_decimal rounded,
                                      s21_decimal truncated) {
  s21_decimal result;
  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_int_eq(s21_is_equal(result, floored), 1);
  ck_assert_int_eq(s21_round(value, &result), 0);
  ck_assert_int_eq(s21_is_equal(result, rounded), 1);
  ck_assert_int_eq(s21_truncate(value, &result), 0);
  ck_assert_int_eq(s21_get_scale(result), 0);
  ck_assert_int_eq(s21_is_equal(result, truncated), 1);
}

START_TEST(s21_other_integer_and_zero) {
  s21_decimal negative_zero = {{0, 0, 0, s21_decimal_flags(28, 1)}};
  s21_decimal zero = {{0}};
  s21_decimal minus_42 = {{42, 0, 0, s21_decimal_flags(0, 1)}};
  s21_decimal minus_42_scaled = {{4200, 0, 0, s21_decimal_flags(2, 1)}};
  s21_decimal max = {{UINT32_MAX, UINT32_MAX, UINT32_MAX, 0}};

  s21_check_integer_results(negative_zero, zero, zero, zero);
  s21_check_integer_results(minus_42_scaled, minus_42, minus_42, minus_42);
  s21_check_integer_results(max, max, max, max);
}
END_TEST

START_TEST(s21_other_fraction_and_halfway) {
  s21_decimal zero = {{0}};
  s21_decimal one = {{1, 0, 0, 0}};
  s21_decimal two = {{2, 0, 0, 0}};
  s21_decimal negative_one = {{1, 0, 0, s21_decimal_flags(0, 1)}};
  s21_decimal negative_two = {{2, 0, 0, s21_decimal_flags(0, 1)}};
  s21_decimal negative_three = {{3, 0, 0, s21_decimal_flags(0, 1)}};

  s21_decimal negative_tiny = {{1, 0, 0, s21_decimal_flags(28, 1)}};
  s21_decimal below_half = {
      {0x97ffffffu, 0x5d378391u, 0x3077b58du, s21_decimal_flags(28, 0)}};
  s21_decimal half = {{5, 0, 0, s21_decimal_flags(1, 0)}};
  s21_decimal above_half = {{15001, 0, 0, s21_decimal_flags(4, 0)}};
  s21_decimal negative_half = {{25, 0, 0, s21_decimal_flags(1, 1)}};

  s21_check_integer_results(negative_tiny, negative_one, zero, zero);
  s21_check_integer_results(below_half, one, one, one);
  s21_check_integer_results(half, zero, one, zero);
  s21_check_integer_results(above_half, one, two, one);
  s21_check_integer_results(negative_half, negative_three, negative_three,
                            negative_two);
}
END_TEST

START_TEST(s21_other_carry_and_high_word) {
  // -(2^64 - 1 + 0.9) carries into the high word when rounded.
  s21_decimal value = {{UINT32_MAX, UINT32_MAX, 9, s21_decimal_flags(1, 1)}};
  s21_decimal rounded = {{0, 0, 1, s21_decimal_flags(0, 1)}};
  s21_decimal truncated = {
      {UINT32_MAX, UINT32_MAX, 0, s21_decimal_flags(0, 1)}};
  s21_check_integer_results(value, rounded, rounded, truncated);

  value = (s21_decimal){
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 0)}};
  truncated = (s21_decimal){{0x99999999u, 0x99999999u, 0x19999999u, 0}};
  rounded = truncated;
  rounded.bits[0]++;
  s21_check_integer_results(value, truncated, rounded, truncated);
}
END_TEST

START_TEST(s21_other_negate_and_alias) {
  s21_decimal value = {{123, UINT32_MAX, 9, s21_decimal_flags(28, 0)}};
  s21_decimal opposite = value;
  opposite.bits[3] = s21_decimal_flags(28, 1);
  s21_decimal copy = value;
  ck_assert_int_eq(s21_negate(copy, &copy), 0);
  ck_assert_int_eq(s21_is_equal(copy, opposite), 1);
  ck_assert_int_eq(s21_negate(copy, &copy), 0);
  ck_assert_int_eq(s21_is_equal(copy, value), 1);

  value = (s21_decimal){{23, 0, 0, s21_decimal_flags(1, 1)}};
  ck_assert_int_eq(s21_floor(value, &value), 0);
  ck_assert_uint_eq(value.bits[0], 3u);
  ck_assert_int_eq(s21_get_sign(value), 1);

  value = (s21_decimal){{0}};
  ck_assert_int_eq(s21_negate(value, &copy), 0);
  ck_assert_int_eq(s21_is_equal(copy, value), 1);
}
END_TEST

START_TEST(s21_other_invalid_arguments) {
  s21_decimal value = {{1, 0, 0, 0}};
  s21_decimal result;
  ck_assert_int_eq(s21_floor(value, NULL), 1);
  ck_assert_int_eq(s21_round(value, NULL), 1);
  ck_assert_int_eq(s21_truncate(value, NULL), 1);
  ck_assert_int_eq(s21_negate(value, NULL), 1);

  const uint32_t invalid_flags[] = {1u, 1u << 30, s21_decimal_flags(29, 0)};
  for (size_t i = 0; i < sizeof(invalid_flags) / sizeof(invalid_flags[0]);
       i++) {
    value.bits[3] = invalid_flags[i];
    ck_assert_int_eq(s21_floor(value, &result), 1);
    ck_assert_int_eq(s21_round(value, &result), 1);
    ck_assert_int_eq(s21_truncate(value, &result), 1);
    ck_assert_int_eq(s21_negate(value, &result), 1);
  }
}
END_TEST

Suite* s21_other_suite(void) {
  Suite* suite = suite_create("s21_other");
  TCase* cases = tcase_create("rounding and negate");
  tcase_add_test(cases, s21_other_integer_and_zero);
  tcase_add_test(cases, s21_other_fraction_and_halfway);
  tcase_add_test(cases, s21_other_carry_and_high_word);
  tcase_add_test(cases, s21_other_negate_and_alias);
  tcase_add_test(cases, s21_other_invalid_arguments);
  suite_add_tcase(suite, cases);
  return suite;
}
