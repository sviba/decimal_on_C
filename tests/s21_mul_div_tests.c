#include "s21_tests.h"

static s21_decimal s21_test_decimal(uint32_t coefficient, int scale, int sign) {
  s21_decimal value = {{coefficient, 0, 0, s21_decimal_flags(scale, sign)}};
  return value;
}

static void s21_assert_value(s21_decimal actual, s21_decimal expected) {
  ck_assert_uint_eq(actual.bits[3] & 0x7F00FFFFu, 0);
  ck_assert_int_le(s21_get_scale(actual), 28);
  ck_assert_int_eq(s21_is_equal(actual, expected), 1);
}

START_TEST(s21_test_mul_signed_fractions) {
  s21_decimal a = s21_test_decimal(125, 2, 1);
  s21_decimal b = s21_test_decimal(24, 1, 0);

  ck_assert_int_eq(s21_mul(a, b, &a), 0);
  s21_assert_value(a, s21_test_decimal(3, 0, 1));
  ck_assert_int_eq(s21_mul(a, a, &a), 0);
  s21_assert_value(a, s21_test_decimal(9, 0, 0));
  ck_assert_int_eq(s21_mul(a, s21_test_decimal(0, 28, 1), &a), 0);
  s21_assert_value(a, s21_test_decimal(0, 0, 0));
}
END_TEST

START_TEST(s21_test_mul_word_carry) {
  s21_decimal a = {{UINT32_MAX, UINT32_MAX, 0, 0}};
  s21_decimal b = {{UINT32_MAX, 0, 0, 0}};
  s21_decimal expected = {{1, UINT32_MAX, UINT32_MAX - 1, 0}};

  ck_assert_int_eq(s21_mul(a, b, &b), 0);
  s21_assert_value(b, expected);
}
END_TEST

START_TEST(s21_test_mul_full_width) {
  s21_decimal a = {{UINT32_MAX, UINT32_MAX, UINT32_MAX, 28u << 16}};
  // (2^96 - 1)^2 / 10^56 округляется до 27 знаков после запятой.
  s21_decimal expected = {{158262358u, 899300158u, 3402823669u, 27u << 16}};
  ck_assert_int_eq(s21_mul(a, a, &a), 0);
  s21_assert_value(a, expected);
}
END_TEST

START_TEST(s21_test_mul_rounding) {
  // На масштабе 28 проверяем середины, а также цифры по обе стороны.
  const uint32_t multipliers[] = {49, 50, 51, 149, 150, 250, 251};
  const uint32_t rounded[] = {0, 0, 1, 1, 2, 2, 3};
  s21_decimal unit = s21_test_decimal(1, 28, 0);
  s21_decimal factor = s21_test_decimal(multipliers[_i], 2, 0);
  s21_decimal result;
  ck_assert_int_eq(s21_mul(unit, factor, &result), 0);
  s21_assert_value(result, s21_test_decimal(rounded[_i], 28, 0));
}
END_TEST

START_TEST(s21_test_overflow) {
  s21_decimal limit = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, _i)}};
  s21_decimal result;
  int overflow = _i ? 2 : 1;
  ck_assert_int_eq(s21_mul(limit, s21_test_decimal(2, 0, 0), &result),
                   overflow);
  ck_assert_int_eq(s21_div(limit, s21_test_decimal(1, 1, 0), &result),
                   overflow);
}
END_TEST

// При возведении в квадрат единственный бит переходит в слово 4 или 5.
START_TEST(s21_test_mul_overflow_in_high_word) {
  s21_decimal operand = {{0, 0, _i == 0 ? 1u : 1u << 16, 0}};
  s21_decimal result;
  ck_assert_int_eq(s21_mul(operand, operand, &result), 1);
}
END_TEST

START_TEST(s21_test_mul_round_carry_to_sixth_word) {
  // (2^81 - 1) * (2^81 + 1) / 2 = 2^161 - 0.5.
  // Округление до чётного 2^161 переносит единицу через пять младших слов.
  s21_decimal a = {{UINT32_MAX, UINT32_MAX, 0x1ffffu, 0}};
  s21_decimal b = {{5u, 0, 0xa0000u, 1u << 16}};
  s21_decimal result;
  ck_assert_int_eq(s21_mul(a, b, &result), 1);
}
END_TEST

START_TEST(s21_test_div_exact) {
  s21_decimal a = s21_test_decimal(15, 1, 1);
  s21_decimal b = s21_test_decimal(125, 2, 1);
  ck_assert_int_eq(s21_div(a, b, &b), 0);
  s21_assert_value(b, s21_test_decimal(12, 1, 0));
  ck_assert_int_eq(s21_div(a, b, &a), 0);
  s21_assert_value(a, s21_test_decimal(125, 2, 1));
}
END_TEST

START_TEST(s21_test_div_recurring) {
  s21_decimal one = s21_test_decimal(1, 0, 0);
  s21_decimal three = s21_test_decimal(3, 0, 0);
  s21_decimal third = {{89478485u, 347537611u, 180700362u, 28u << 16}};
  s21_decimal two_thirds = {{178956971u, 695075222u, 361400724u, 28u << 16}};
  s21_decimal result;
  ck_assert_int_eq(s21_div(one, three, &result), 0);
  s21_assert_value(result, third);
  ck_assert_int_eq(s21_div(s21_test_decimal(2, 0, 0), three, &result), 0);
  s21_assert_value(result, two_thirds);
}
END_TEST

START_TEST(s21_test_div_extreme_scales) {
  s21_decimal unit = s21_test_decimal(1, 28, 0);
  s21_decimal one = s21_test_decimal(1, 0, 0);
  s21_decimal ten_to_28 = {{268435456u, 1042612833u, 542101086u, 0}};
  s21_decimal limit = {{UINT32_MAX, UINT32_MAX, UINT32_MAX, 0}};
  s21_decimal result;
  ck_assert_int_eq(s21_div(one, unit, &result), 0);
  s21_assert_value(result, ten_to_28);
  ck_assert_int_eq(s21_div(unit, limit, &result), 0);
  s21_assert_value(result, s21_test_decimal(0, 0, 0));
  ck_assert_int_eq(s21_div(limit, limit, &result), 0);
  s21_assert_value(result, one);
}
END_TEST

START_TEST(s21_test_div_rounding) {
  const uint32_t numerators[] = {1, 3, 5, 4999, 5001, 43};
  const uint32_t denominators[] = {2, 2, 2, 10000, 10000, 17};
  const uint32_t rounded[] = {0, 2, 2, 0, 1, 3};
  s21_decimal a = s21_test_decimal(numerators[_i], 28, 1);
  s21_decimal b = s21_test_decimal(denominators[_i], 0, 0);
  s21_decimal result;
  ck_assert_int_eq(s21_div(a, b, &result), 0);
  s21_assert_value(result, s21_test_decimal(rounded[_i], 28, 1));
}
END_TEST

START_TEST(s21_test_div_rounding_at_limit) {
  s21_decimal limit = {{UINT32_MAX, UINT32_MAX, UINT32_MAX, 0}};
  s21_decimal expected = {{0, 0, 0x80000000u, 0}};
  ck_assert_int_eq(s21_div(limit, s21_test_decimal(2, 0, 0), &limit), 0);
  s21_assert_value(limit, expected);
}
END_TEST

START_TEST(s21_test_div_limit_with_remainder) {
  uint32_t flags = s21_decimal_flags(0, _i);
  s21_decimal limit = {{UINT32_MAX, UINT32_MAX, UINT32_MAX, flags}};
  s21_decimal result;

  // Модуль частного равен MAX + 35/99 и округляется до MAX.
  s21_decimal numerator = {{0xd70a3d70u, 0x0a3d70a3u, 0xfd70a3d7u, flags}};
  ck_assert_int_eq(s21_div(numerator, s21_test_decimal(99, 2, 0), &result), 0);
  s21_assert_value(result, limit);

  // Модуль следующего частного равен MAX + 5/9.
  numerator = (s21_decimal){{0x66666666u, 0x66666666u, 0xe6666666u, flags}};
  s21_decimal divisor = s21_test_decimal(9, 1, 0);
  ck_assert_int_eq(s21_div(numerator, divisor, &result), _i ? 2 : 1);

  // При масштабе числителя 1 округление даёт целое (MAX + 5) / 10.
  numerator.bits[3] = s21_decimal_flags(1, _i);
  s21_decimal rounded = {{0x9999999au, 0x99999999u, 0x19999999u, flags}};
  ck_assert_int_eq(s21_div(numerator, divisor, &result), 0);
  s21_assert_value(result, rounded);
}
END_TEST

START_TEST(s21_test_div_full_width_denominator) {
  s21_decimal limit = {{UINT32_MAX, UINT32_MAX, UINT32_MAX, 0}};
  s21_decimal numerator = limit;
  s21_decimal result;
  numerator.bits[0] -= 3;
  ck_assert_int_eq(s21_div(numerator, limit, &result), 0);
  s21_assert_value(result, s21_test_decimal(1, 0, 0));

  // 3/MAX меньше половины единицы масштаба 28, а 4/MAX больше.
  numerator.bits[0]--;
  s21_decimal below_one = {{0x0fffffffu, 0x3e250261u, 0x204fce5eu, 28u << 16}};
  ck_assert_int_eq(s21_div(numerator, limit, &result), 0);
  s21_assert_value(result, below_one);
}
END_TEST

START_TEST(s21_test_div_zero) {
  s21_decimal zero = s21_test_decimal(0, 17, 1);
  s21_decimal one = s21_test_decimal(1, 0, 0);
  s21_decimal result;
  ck_assert_int_eq(s21_div(zero, one, &result), 0);
  s21_assert_value(result, zero);
  ck_assert_int_eq(s21_div(one, zero, &result), 3);
  ck_assert_int_eq(s21_div(zero, zero, &result), 3);
}
END_TEST

START_TEST(s21_test_null_arithmetic_result) {
  s21_decimal one = s21_test_decimal(1, 0, 0);
  ck_assert_int_eq(s21_add(one, one, NULL), 4);
  ck_assert_int_eq(s21_sub(one, one, NULL), 4);
  ck_assert_int_eq(s21_mul(one, one, NULL), 4);
  ck_assert_int_eq(s21_div(one, one, NULL), 4);
  ck_assert_int_eq(s21_div(one, (s21_decimal){0}, NULL), 4);
}
END_TEST

Suite* s21_mul_div_suite(void) {
  Suite* suite = suite_create("Умножение и деление");
  TCase* tc = tcase_create("Арифметика");
  tcase_add_test(tc, s21_test_mul_signed_fractions);
  tcase_add_test(tc, s21_test_mul_word_carry);
  tcase_add_test(tc, s21_test_mul_full_width);
  tcase_add_loop_test(tc, s21_test_mul_rounding, 0, 7);
  tcase_add_loop_test(tc, s21_test_overflow, 0, 2);
  tcase_add_loop_test(tc, s21_test_mul_overflow_in_high_word, 0, 2);
  tcase_add_test(tc, s21_test_mul_round_carry_to_sixth_word);
  tcase_add_test(tc, s21_test_div_exact);
  tcase_add_test(tc, s21_test_div_recurring);
  tcase_add_test(tc, s21_test_div_extreme_scales);
  tcase_add_loop_test(tc, s21_test_div_rounding, 0, 6);
  tcase_add_test(tc, s21_test_div_rounding_at_limit);
  tcase_add_loop_test(tc, s21_test_div_limit_with_remainder, 0, 2);
  tcase_add_test(tc, s21_test_div_full_width_denominator);
  tcase_add_test(tc, s21_test_div_zero);
  tcase_add_test(tc, s21_test_null_arithmetic_result);
  suite_add_tcase(suite, tc);
  return suite;
}
