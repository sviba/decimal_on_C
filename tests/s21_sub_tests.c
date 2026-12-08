#include "s21_tests.h"

static void assert_decimal_eq(s21_decimal actual, s21_decimal expected) {
  for (int i = 0; i < 4; i++) {
    ck_assert_uint_eq(actual.bits[i], expected.bits[i]);
  }
}

// =========================================================================
// БЛОК 1: БАЗОВОЕ ВЫЧИТАНИЕ И ЗНАКИ
// =========================================================================

START_TEST(test_sub_positive_result) {
  s21_decimal a = {{125u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{25u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{100u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_negative_result) {
  s21_decimal a = {{25u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{125u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{100u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_negative_operands_first_magnitude_larger) {
  s21_decimal a = {{125u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal b = {{25u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal expected = {{100u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_negative_operands_second_magnitude_larger) {
  s21_decimal a = {{25u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal b = {{125u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal expected = {{100u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_equal_positive_values) {
  s21_decimal a = {{12345u, 0u, 0u, s21_decimal_flags(4, 0)}};
  s21_decimal b = {{12345u, 0u, 0u, s21_decimal_flags(4, 0)}};
  s21_decimal expected = {{0u, 0u, 0u, s21_decimal_flags(4, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_equal_negative_values) {
  s21_decimal a = {{123456u, 0u, 0u, s21_decimal_flags(2, 1)}};
  s21_decimal b = {{123456u, 0u, 0u, s21_decimal_flags(2, 1)}};
  s21_decimal expected = {{0u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_equal_values_different_scales) {
  s21_decimal a = {{10u, 0u, 0u, s21_decimal_flags(1, 0)}};
  s21_decimal b = {{100u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal expected = {{0u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_fraction_same_scale) {
  s21_decimal a = {{12345u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal b = {{2345u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal expected = {{10000u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_different_scales_first_magnitude_smaller) {
  s21_decimal a = {{12u, 0u, 0u, s21_decimal_flags(1, 0)}};
  s21_decimal b = {{345u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal expected = {{225u, 0u, 0u, s21_decimal_flags(2, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_different_scales_first_magnitude_larger) {
  s21_decimal a = {{345u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal b = {{12u, 0u, 0u, s21_decimal_flags(1, 0)}};
  s21_decimal expected = {{225u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_negative_different_scales_positive_result) {
  s21_decimal a = {{12u, 0u, 0u, s21_decimal_flags(1, 1)}};
  s21_decimal b = {{345u, 0u, 0u, s21_decimal_flags(2, 1)}};
  s21_decimal expected = {{225u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_negative_different_scales_negative_result) {
  s21_decimal a = {{345u, 0u, 0u, s21_decimal_flags(2, 1)}};
  s21_decimal b = {{12u, 0u, 0u, s21_decimal_flags(1, 1)}};
  s21_decimal expected = {{225u, 0u, 0u, s21_decimal_flags(2, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

// =========================================================================
// БЛОК 2: НУЛИ И МАКСИМАЛЬНЫЕ ЗНАЧЕНИЯ
// =========================================================================

START_TEST(test_sub_zero_minus_positive) {
  s21_decimal a = {{0u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{123u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{123u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_positive_minus_zero) {
  s21_decimal a = {{123u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{0u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{123u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_negative_zero_minus_positive) {
  s21_decimal a = {{0u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal b = {{123u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{123u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_positive_minus_negative_zero) {
  s21_decimal a = {{123u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{0u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal expected = {{123u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_maximum_minus_one) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{1u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {
      {UINT32_MAX - 1u, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_zero_minus_maximum) {
  s21_decimal a = {{0u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal b = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_maximum_equal_maximum) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal b = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{0u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_negative_maximum_equal_negative_maximum) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal b = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal expected = {{0u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

// =========================================================================
// БЛОК 3: ЗАЁМ МЕЖДУ 32-БИТНЫМИ ЯЧЕЙКАМИ
// =========================================================================

START_TEST(test_sub_borrow_from_middle_to_low) {
  s21_decimal a = {{0u, 1u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{1u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{UINT32_MAX, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_borrow_from_high_to_middle) {
  s21_decimal a = {{0u, 0u, 1u, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{0u, 1u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{0u, UINT32_MAX, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_borrow_through_low_and_middle) {
  s21_decimal a = {{0u, 0u, 1u, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{1u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {
      {UINT32_MAX, UINT32_MAX, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_compare_using_highest_mantissa_word) {
  s21_decimal a = {{0u, 0u, 1u, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{UINT32_MAX, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{1u, UINT32_MAX, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_compare_highest_word_negative_result) {
  s21_decimal a = {{UINT32_MAX, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{0u, 0u, 1u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{1u, UINT32_MAX, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

// =========================================================================
// БЛОК 4: ВЫЧИТАНИЕ С РАЗНЫМИ ЗНАКАМИ (СЛОЖЕНИЕ МАНТИСС)
// =========================================================================

START_TEST(test_sub_positive_minus_negative) {
  s21_decimal a = {{5u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{3u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal expected = {{8u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_negative_minus_positive) {
  s21_decimal a = {{5u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal b = {{3u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{8u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_opposite_signs_different_scales_positive) {
  s21_decimal a = {{12u, 0u, 0u, s21_decimal_flags(1, 0)}};
  s21_decimal b = {{345u, 0u, 0u, s21_decimal_flags(2, 1)}};
  s21_decimal expected = {{465u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_opposite_signs_different_scales_negative) {
  s21_decimal a = {{12u, 0u, 0u, s21_decimal_flags(1, 1)}};
  s21_decimal b = {{345u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal expected = {{465u, 0u, 0u, s21_decimal_flags(2, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_positive_overflow) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{1u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal expected = {{0u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 1);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_negative_overflow) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal b = {{1u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{0u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 2);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_two_maximum_opposite_signs_positive_overflow) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal b = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal expected = {{0u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 1);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_two_maximum_opposite_signs_negative_overflow) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal b = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{0u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 2);
  assert_decimal_eq(result, expected);
}
END_TEST

// =========================================================================
// БЛОК 5: МАСШТАБ 28 И РАБОТА С ШЕСТЬЮ ЯЧЕЙКАМИ
// =========================================================================

START_TEST(test_sub_scale_28) {
  s21_decimal a = {{2u, 0u, 0u, s21_decimal_flags(28, 0)}};
  s21_decimal b = {{1u, 0u, 0u, s21_decimal_flags(28, 0)}};
  s21_decimal expected = {{1u, 0u, 0u, s21_decimal_flags(28, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_one_minus_minimum_scale) {
  s21_decimal a = {{1u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{1u, 0u, 0u, s21_decimal_flags(28, 0)}};
  s21_decimal expected = {
      {268435455u, 1042612833u, 542101086u, s21_decimal_flags(28, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_minimum_scale_minus_one) {
  s21_decimal a = {{1u, 0u, 0u, s21_decimal_flags(28, 0)}};
  s21_decimal b = {{1u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {
      {268435455u, 1042612833u, 542101086u, s21_decimal_flags(28, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_maximum_minus_minimum_scale) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{1u, 0u, 0u, s21_decimal_flags(28, 0)}};
  s21_decimal expected = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_minimum_scale_minus_maximum) {
  s21_decimal a = {{1u, 0u, 0u, s21_decimal_flags(28, 0)}};
  s21_decimal b = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_opposite_maximum_scale_28_normalizes) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(28, 0)}};
  s21_decimal b = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(28, 1)}};
  s21_decimal expected = {
      {858993459u, 858993459u, 858993459u, s21_decimal_flags(27, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

// =========================================================================
// БЛОК 6: ОКРУГЛЕНИЕ ПРИ НОРМАЛИЗАЦИИ
// =========================================================================

START_TEST(test_sub_maximum_minus_point_four) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{4u, 0u, 0u, s21_decimal_flags(1, 0)}};
  s21_decimal expected = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_maximum_minus_point_five_tie_even) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{5u, 0u, 0u, s21_decimal_flags(1, 0)}};
  s21_decimal expected = {
      {UINT32_MAX - 1u, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_maximum_minus_one_point_five_tie_odd) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{15u, 0u, 0u, s21_decimal_flags(1, 0)}};
  s21_decimal expected = {
      {UINT32_MAX - 1u, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_maximum_minus_point_six) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{6u, 0u, 0u, s21_decimal_flags(1, 0)}};
  s21_decimal expected = {
      {UINT32_MAX - 1u, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_negative_maximum_minus_negative_point_five) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal b = {{5u, 0u, 0u, s21_decimal_flags(1, 1)}};
  s21_decimal expected = {
      {UINT32_MAX - 1u, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_maximum_plus_point_four_rounds_to_maximum) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{4u, 0u, 0u, s21_decimal_flags(1, 1)}};
  s21_decimal expected = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_maximum_plus_point_five_overflows) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{5u, 0u, 0u, s21_decimal_flags(1, 1)}};
  s21_decimal expected = {{0u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 1);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_maximum_scale_one_extra_division) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 0)}};
  s21_decimal b = {{6u, 0u, 0u, s21_decimal_flags(2, 1)}};
  s21_decimal expected = {
      {2576980378u, 2576980377u, 429496729u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_negative_maximum_scale_one_extra_division) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 1)}};
  s21_decimal b = {{6u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal expected = {
      {2576980378u, 2576980377u, 429496729u, s21_decimal_flags(0, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_maximum_scale_one_extra_division_exact_half) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 0)}};
  s21_decimal b = {{5u, 0u, 0u, s21_decimal_flags(2, 1)}};
  s21_decimal expected = {
      {2576980378u, 2576980377u, 429496729u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_maximum_scale_one_extra_division_sticky) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 0)}};
  s21_decimal b = {{55u, 0u, 0u, s21_decimal_flags(3, 1)}};
  s21_decimal expected = {
      {2576980378u, 2576980377u, 429496729u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_maximum_scale_one_no_extra_division_below_half) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 0)}};
  s21_decimal b = {{4u, 0u, 0u, s21_decimal_flags(2, 1)}};
  s21_decimal expected = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

// =========================================================================
// БЛОК 7: РАБОТА С УКАЗАТЕЛЕМ РЕЗУЛЬТАТА
// =========================================================================

START_TEST(test_sub_result_aliases_first_operand) {
  s21_decimal a = {{12u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{34u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{22u, 0u, 0u, s21_decimal_flags(0, 1)}};
  ck_assert_int_eq(s21_sub(a, b, &a), 0);
  assert_decimal_eq(a, expected);
}
END_TEST

START_TEST(test_sub_result_aliases_second_operand) {
  s21_decimal a = {{34u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{12u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{22u, 0u, 0u, s21_decimal_flags(0, 0)}};
  ck_assert_int_eq(s21_sub(a, b, &b), 0);
  assert_decimal_eq(b, expected);
}
END_TEST

START_TEST(test_sub_negative_zero_minus_positive_zero_preserves_sign) {
  s21_decimal a = {{0u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal b = {{0u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{0u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

// =========================================================================
// ДОПОЛНИТЕЛЬНЫЕ ПРОВЕРКИ ВЫРАВНИВАНИЯ И ГРАНИЦ
// =========================================================================

START_TEST(test_sub_equal_large_values_after_scale_alignment) {
  s21_decimal a = {{1u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal b = {
      {268435456u, 1042612833u, 542101086u, s21_decimal_flags(28, 0)}};
  s21_decimal expected = {{0u, 0u, 0u, s21_decimal_flags(28, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_zero_minus_minimum_scale) {
  s21_decimal a = {{0u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{1u, 0u, 0u, s21_decimal_flags(28, 0)}};
  s21_decimal expected = {{1u, 0u, 0u, s21_decimal_flags(28, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_minimum_scale_minus_zero) {
  s21_decimal a = {{1u, 0u, 0u, s21_decimal_flags(28, 0)}};
  s21_decimal b = {{0u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{1u, 0u, 0u, s21_decimal_flags(28, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_maximum_plus_minimum_scale_rounds_to_maximum) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{1u, 0u, 0u, s21_decimal_flags(28, 1)}};
  s21_decimal expected = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_negative_maximum_minus_minimum_scale_rounds_to_maximum) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal b = {{1u, 0u, 0u, s21_decimal_flags(28, 0)}};
  s21_decimal expected = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_sticky_below_half_does_not_round) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{14u, 0u, 0u, s21_decimal_flags(2, 1)}};
  s21_decimal expected = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_sticky_above_half_positive_overflow) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{64u, 0u, 0u, s21_decimal_flags(2, 1)}};
  s21_decimal expected = {{0u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 1);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_sticky_above_half_negative_overflow) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal b = {{64u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal expected = {{0u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 2);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_negative_half_rounding_overflow) {
  s21_decimal a = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal b = {{5u, 0u, 0u, s21_decimal_flags(1, 0)}};
  s21_decimal expected = {{0u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_sub(a, b, &result), 2);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_sub_result_aliases_first_operand_opposite_signs) {
  s21_decimal a = {{5u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal b = {{3u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal expected = {{8u, 0u, 0u, s21_decimal_flags(0, 0)}};
  ck_assert_int_eq(s21_sub(a, b, &a), 0);
  assert_decimal_eq(a, expected);
}
END_TEST

// =========================================================================
// РЕГИСТРАЦИЯ ТЕСТОВ
// =========================================================================

static void add_basic_sub_tests(TCase* tc) {
  tcase_add_test(tc, test_sub_positive_result);
  tcase_add_test(tc, test_sub_negative_result);
  tcase_add_test(tc, test_sub_negative_operands_first_magnitude_larger);
  tcase_add_test(tc, test_sub_negative_operands_second_magnitude_larger);
  tcase_add_test(tc, test_sub_equal_positive_values);
  tcase_add_test(tc, test_sub_equal_negative_values);
  tcase_add_test(tc, test_sub_equal_values_different_scales);
  tcase_add_test(tc, test_sub_fraction_same_scale);
  tcase_add_test(tc, test_sub_different_scales_first_magnitude_smaller);
  tcase_add_test(tc, test_sub_different_scales_first_magnitude_larger);
  tcase_add_test(tc, test_sub_negative_different_scales_positive_result);
  tcase_add_test(tc, test_sub_negative_different_scales_negative_result);
}

static void add_zero_and_borrow_sub_tests(TCase* tc) {
  tcase_add_test(tc, test_sub_zero_minus_positive);
  tcase_add_test(tc, test_sub_positive_minus_zero);
  tcase_add_test(tc, test_sub_negative_zero_minus_positive);
  tcase_add_test(tc, test_sub_positive_minus_negative_zero);
  tcase_add_test(tc, test_sub_maximum_minus_one);
  tcase_add_test(tc, test_sub_zero_minus_maximum);
  tcase_add_test(tc, test_sub_maximum_equal_maximum);
  tcase_add_test(tc, test_sub_negative_maximum_equal_negative_maximum);
  tcase_add_test(tc, test_sub_borrow_from_middle_to_low);
  tcase_add_test(tc, test_sub_borrow_from_high_to_middle);
  tcase_add_test(tc, test_sub_borrow_through_low_and_middle);
  tcase_add_test(tc, test_sub_compare_using_highest_mantissa_word);
  tcase_add_test(tc, test_sub_compare_highest_word_negative_result);
}

static void add_opposite_sign_sub_tests(TCase* tc) {
  tcase_add_test(tc, test_sub_positive_minus_negative);
  tcase_add_test(tc, test_sub_negative_minus_positive);
  tcase_add_test(tc, test_sub_opposite_signs_different_scales_positive);
  tcase_add_test(tc, test_sub_opposite_signs_different_scales_negative);
  tcase_add_test(tc, test_sub_positive_overflow);
  tcase_add_test(tc, test_sub_negative_overflow);
  tcase_add_test(tc, test_sub_two_maximum_opposite_signs_positive_overflow);
  tcase_add_test(tc, test_sub_two_maximum_opposite_signs_negative_overflow);
}

static void add_scale_and_rounding_sub_tests(TCase* tc) {
  tcase_add_test(tc, test_sub_scale_28);
  tcase_add_test(tc, test_sub_one_minus_minimum_scale);
  tcase_add_test(tc, test_sub_minimum_scale_minus_one);
  tcase_add_test(tc, test_sub_maximum_minus_minimum_scale);
  tcase_add_test(tc, test_sub_minimum_scale_minus_maximum);
  tcase_add_test(tc, test_sub_opposite_maximum_scale_28_normalizes);
  tcase_add_test(tc, test_sub_maximum_minus_point_four);
  tcase_add_test(tc, test_sub_maximum_minus_point_five_tie_even);
  tcase_add_test(tc, test_sub_maximum_minus_one_point_five_tie_odd);
  tcase_add_test(tc, test_sub_maximum_minus_point_six);
  tcase_add_test(tc, test_sub_negative_maximum_minus_negative_point_five);
  tcase_add_test(tc, test_sub_maximum_plus_point_four_rounds_to_maximum);
  tcase_add_test(tc, test_sub_maximum_plus_point_five_overflows);
  tcase_add_test(tc, test_sub_maximum_scale_one_extra_division);
  tcase_add_test(tc, test_sub_negative_maximum_scale_one_extra_division);
  tcase_add_test(tc, test_sub_maximum_scale_one_extra_division_exact_half);
  tcase_add_test(tc, test_sub_maximum_scale_one_extra_division_sticky);
  tcase_add_test(tc, test_sub_maximum_scale_one_no_extra_division_below_half);
}

static void add_alias_sub_tests(TCase* tc) {
  tcase_add_test(tc, test_sub_result_aliases_first_operand);
  tcase_add_test(tc, test_sub_result_aliases_second_operand);
  tcase_add_test(tc, test_sub_result_aliases_first_operand_opposite_signs);
}

static void add_additional_sub_tests(TCase* tc) {
  tcase_add_test(tc, test_sub_negative_zero_minus_positive_zero_preserves_sign);
  tcase_add_test(tc, test_sub_equal_large_values_after_scale_alignment);
  tcase_add_test(tc, test_sub_zero_minus_minimum_scale);
  tcase_add_test(tc, test_sub_minimum_scale_minus_zero);
  tcase_add_test(tc, test_sub_maximum_plus_minimum_scale_rounds_to_maximum);
  tcase_add_test(
      tc, test_sub_negative_maximum_minus_minimum_scale_rounds_to_maximum);
  tcase_add_test(tc, test_sub_sticky_below_half_does_not_round);
  tcase_add_test(tc, test_sub_sticky_above_half_positive_overflow);
  tcase_add_test(tc, test_sub_sticky_above_half_negative_overflow);
  tcase_add_test(tc, test_sub_negative_half_rounding_overflow);
}

Suite* s21_sub_suite(void) {
  Suite* s = suite_create("s21_sub_suite");
  TCase* tc = tcase_create("Sub_Tests");

  add_basic_sub_tests(tc);
  add_zero_and_borrow_sub_tests(tc);
  add_opposite_sign_sub_tests(tc);
  add_scale_and_rounding_sub_tests(tc);
  add_alias_sub_tests(tc);
  add_additional_sub_tests(tc);

  suite_add_tcase(s, tc);
  return s;
}