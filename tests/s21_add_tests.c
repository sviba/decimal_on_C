#include "s21_tests.h"

static void assert_decimal_eq(s21_decimal actual, s21_decimal expected) {
  for (int i = 0; i < 4; i++) {
    ck_assert_uint_eq(actual.bits[i], expected.bits[i]);
  }
}

// =========================================================================
// БЛОК 1: БАЗОВОЕ СЛОЖЕНИЕ
// =========================================================================

START_TEST(test_add_positive_integers) {
  s21_decimal value_1 = {{125u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {{375u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{500u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_negative_integers) {
  s21_decimal value_1 = {{125u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal value_2 = {{375u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal expected = {{500u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_positive_fractions) {
  s21_decimal value_1 = {{1234u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal value_2 = {{5678u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal expected = {{6912u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

// =========================================================================
// БЛОК 2: ВЫРАВНИВАНИЕ МАСШТАБОВ
// =========================================================================

START_TEST(test_add_different_scales) {
  s21_decimal value_1 = {{12u, 0u, 0u, s21_decimal_flags(1, 0)}};
  s21_decimal value_2 = {{345u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal expected = {{465u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_different_scales_reverse_order) {
  s21_decimal value_1 = {{345u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal value_2 = {{12u, 0u, 0u, s21_decimal_flags(1, 0)}};
  s21_decimal expected = {{465u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_scale_28) {
  s21_decimal value_1 = {{1u, 0u, 0u, s21_decimal_flags(28, 0)}};
  s21_decimal value_2 = {{1u, 0u, 0u, s21_decimal_flags(28, 0)}};
  s21_decimal expected = {{2u, 0u, 0u, s21_decimal_flags(28, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_negative_scale_28) {
  s21_decimal value_1 = {{1u, 0u, 0u, s21_decimal_flags(28, 1)}};
  s21_decimal value_2 = {{1u, 0u, 0u, s21_decimal_flags(28, 1)}};
  s21_decimal expected = {{2u, 0u, 0u, s21_decimal_flags(28, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_zero_with_value) {
  s21_decimal value_1 = {{0u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {{1234u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal expected = {{1234u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_scale_28_zero_and_integer) {
  s21_decimal value_1 = {{0u, 0u, 0u, s21_decimal_flags(28, 0)}};
  s21_decimal value_2 = {{1u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {
      {268435456u, 1042612833u, 542101086u, s21_decimal_flags(28, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_large_scale_alignment_and_normalization) {
  s21_decimal value_1 = {{123u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {{0u, 0u, 0u, s21_decimal_flags(28, 0)}};
  s21_decimal expected = {
      {2348810240u, 337520979u, 666784336u, s21_decimal_flags(26, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

// =========================================================================
// БЛОК 3: ПЕРЕНОСЫ МЕЖДУ 32-БИТНЫМИ ЯЧЕЙКАМИ
// =========================================================================

START_TEST(test_add_result_aliases_first_operand) {
  s21_decimal value_1 = {{12u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {{34u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{46u, 0u, 0u, s21_decimal_flags(0, 0)}};

  ck_assert_int_eq(s21_add(value_1, value_2, &value_1), 0);
  assert_decimal_eq(value_1, expected);
}
END_TEST

START_TEST(test_add_result_aliases_second_operand) {
  s21_decimal value_1 = {{12u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {{34u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{46u, 0u, 0u, s21_decimal_flags(0, 0)}};

  ck_assert_int_eq(s21_add(value_1, value_2, &value_2), 0);
  assert_decimal_eq(value_2, expected);
}
END_TEST

START_TEST(test_add_carry_from_low_to_middle) {
  s21_decimal value_1 = {{UINT32_MAX, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {{1u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{0u, 1u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_carry_from_middle_to_high) {
  s21_decimal value_1 = {{0u, UINT32_MAX, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {{0u, 1u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{0u, 0u, 1u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_carry_through_all_three_words) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX - 1u, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {{1u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{0u, 0u, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

// =========================================================================
// БЛОК 4: РАЗНЫЕ ЗНАКИ (СЛОЖЕНИЕ ЧЕРЕЗ ВЫЧИТАНИЕ)
// =========================================================================

START_TEST(test_add_positive_and_negative_result_positive) {
  s21_decimal value_1 = {{8u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {{5u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal expected = {{3u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_positive_and_negative_result_negative) {
  s21_decimal value_1 = {{5u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {{8u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal expected = {{3u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_negative_and_positive_result_positive) {
  s21_decimal value_1 = {{5u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal value_2 = {{8u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{3u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_negative_and_positive_result_negative) {
  s21_decimal value_1 = {{8u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal value_2 = {{5u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{3u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_opposite_values_cancel) {
  s21_decimal value_1 = {{12345u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal value_2 = {{12345u, 0u, 0u, s21_decimal_flags(2, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  ck_assert_uint_eq(result.bits[0], 0u);
  ck_assert_uint_eq(result.bits[1], 0u);
  ck_assert_uint_eq(result.bits[2], 0u);
  ck_assert_int_eq(s21_get_sign(result), 0);
}
END_TEST

START_TEST(test_add_opposite_signs_with_different_scales) {
  s21_decimal value_1 = {{12u, 0u, 0u, s21_decimal_flags(1, 0)}};
  s21_decimal value_2 = {{45u, 0u, 0u, s21_decimal_flags(2, 1)}};
  s21_decimal expected = {{75u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_negative_opposite_signs_with_different_scales) {
  s21_decimal value_1 = {{12u, 0u, 0u, s21_decimal_flags(1, 1)}};
  s21_decimal value_2 = {{45u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal expected = {{75u, 0u, 0u, s21_decimal_flags(2, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

// =========================================================================
// БЛОК 5: МАКСИМАЛЬНАЯ МАНТИССА И ПЕРЕПОЛНЕНИЕ
// =========================================================================

START_TEST(test_add_max_with_zero) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {{0u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_positive_overflow_max_plus_one) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {{1u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{0u, 0u, 0u, 0u}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 1);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_negative_overflow_max_plus_one) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal value_2 = {{1u, 0u, 0u, s21_decimal_flags(0, 1)}};
  s21_decimal expected = {{0u, 0u, 0u, 0u}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 2);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_two_positive_max_values_overflow) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal expected = {{0u, 0u, 0u, 0u}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 1);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_two_negative_max_values_overflow) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal value_2 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal expected = {{0u, 0u, 0u, 0u}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 2);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_positive_max_and_negative_max_cancel) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal expected = {{0u, 0u, 0u, 0u}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

// =========================================================================
// БЛОК 6: НОРМАЛИЗАЦИЯ И ОКРУГЛЕНИЕ
// =========================================================================

START_TEST(test_add_normalize_exact_sum) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 0)}};
  s21_decimal value_2 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 0)}};
  s21_decimal expected = {
      {858993459u, 858993459u, 858993459u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_max_plus_less_than_half_stays_max) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {
      {2684354560u, 2135032051u, 216840434u, s21_decimal_flags(28, 0)}};
  s21_decimal expected = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_rounding_causes_positive_overflow) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {
      {2281701376u, 521306416u, 271050543u, s21_decimal_flags(28, 0)}};
  s21_decimal expected = {{0u, 0u, 0u, 0u}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 1);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_rounding_causes_negative_overflow) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal value_2 = {
      {2281701376u, 521306416u, 271050543u, s21_decimal_flags(28, 1)}};
  s21_decimal expected = {{0u, 0u, 0u, 0u}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 2);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_round_remainder_four) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 0)}};
  s21_decimal value_2 = {{9u, 0u, 0u, s21_decimal_flags(1, 0)}};
  s21_decimal expected = {
      {2576980378u, 2576980377u, 429496729u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_round_half_to_even) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 0)}};
  s21_decimal value_2 = {{10u, 0u, 0u, s21_decimal_flags(1, 0)}};
  s21_decimal expected = {
      {2576980378u, 2576980377u, 429496729u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_round_half_odd_to_even) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 0)}};
  s21_decimal value_2 = {{20u, 0u, 0u, s21_decimal_flags(1, 0)}};
  s21_decimal expected = {
      {2576980380u, 2576980377u, 429496729u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_round_remainder_six) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 0)}};
  s21_decimal value_2 = {{11u, 0u, 0u, s21_decimal_flags(1, 0)}};
  s21_decimal expected = {
      {2576980379u, 2576980377u, 429496729u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_negative_rounding_normalization) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 1)}};
  s21_decimal value_2 = {{20u, 0u, 0u, s21_decimal_flags(1, 1)}};
  s21_decimal expected = {
      {2576980380u, 2576980377u, 429496729u, s21_decimal_flags(0, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_negative_max_mantissa_half_rounding_extra_division) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 1)}};
  s21_decimal value_2 = {{5u, 0u, 0u, s21_decimal_flags(2, 1)}};
  s21_decimal expected = {
      {2576980378u, 2576980377u, 429496729u, s21_decimal_flags(0, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_max_mantissa_half_rounding_extra_division) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 0)}};
  s21_decimal value_2 = {{5u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal expected = {
      {2576980378u, 2576980377u, 429496729u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_sticky_bit_exact_half_even) {
  s21_decimal value_1 = {
      {4294967284u, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {
      {2281701376u, 521306416u, 271050543u, s21_decimal_flags(28, 0)}};
  s21_decimal expected = {
      {4294967284u, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_sticky_bit_exact_half_odd) {
  s21_decimal value_1 = {
      {4294967285u, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {
      {2281701376u, 521306416u, 271050543u, s21_decimal_flags(28, 0)}};
  s21_decimal expected = {
      {4294967286u, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_sticky_bit_greater_than_half) {
  s21_decimal value_1 = {
      {4294967284u, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {
      {2281701377u, 521306416u, 271050543u, s21_decimal_flags(28, 0)}};
  s21_decimal expected = {
      {4294967285u, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_sticky_bit_less_than_half) {
  s21_decimal value_1 = {
      {4294967284u, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {
      {2684354561u, 2135032051u, 216840434u, s21_decimal_flags(28, 0)}};
  s21_decimal expected = {
      {4294967284u, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

// =========================================================================
// ДОПОЛНИТЕЛЬНЫЕ КРАЕВЫЕ СЛУЧАИ МАКСИМАЛЬНОЙ МАНТИССЫ
// =========================================================================

START_TEST(test_add_max_remainder_four_keeps_scale) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 0)}};
  s21_decimal value_2 = {{4u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal expected = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_max_remainder_six_extra_division) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 0)}};
  s21_decimal value_2 = {{6u, 0u, 0u, s21_decimal_flags(2, 0)}};
  s21_decimal expected = {
      {2576980378u, 2576980377u, 429496729u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_max_remainder_five_sticky_extra_division) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 0)}};
  s21_decimal value_2 = {{55u, 0u, 0u, s21_decimal_flags(3, 0)}};
  s21_decimal expected = {
      {2576980378u, 2576980377u, 429496729u, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_negative_max_remainder_six_extra_division) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 1)}};
  s21_decimal value_2 = {{6u, 0u, 0u, s21_decimal_flags(2, 1)}};
  s21_decimal expected = {
      {2576980378u, 2576980377u, 429496729u, s21_decimal_flags(0, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_negative_max_remainder_five_sticky_extra_division) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(1, 1)}};
  s21_decimal value_2 = {{55u, 0u, 0u, s21_decimal_flags(3, 1)}};
  s21_decimal expected = {
      {2576980378u, 2576980377u, 429496729u, s21_decimal_flags(0, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_max_plus_six_tenths_overflow_positive) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {
      {1879048192u, 3202548077u, 325260651u, s21_decimal_flags(28, 0)}};
  s21_decimal expected = {{0u, 0u, 0u, 0u}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 1);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_max_plus_six_tenths_overflow_negative) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal value_2 = {
      {1879048192u, 3202548077u, 325260651u, s21_decimal_flags(28, 1)}};
  s21_decimal expected = {{0u, 0u, 0u, 0u}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 2);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_two_positive_max_values_scale_28) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(28, 0)}};
  s21_decimal value_2 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(28, 0)}};
  s21_decimal expected = {
      {858993459u, 858993459u, 858993459u, s21_decimal_flags(27, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_two_negative_max_values_scale_28) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(28, 1)}};
  s21_decimal value_2 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(28, 1)}};
  s21_decimal expected = {
      {858993459u, 858993459u, 858993459u, s21_decimal_flags(27, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

// Проверяем перенос при округлении из bits[0] в bits[1].
START_TEST(test_add_rounding_carry_from_low_to_middle) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX - 1u, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {{6u, 0u, 0u, s21_decimal_flags(1, 0)}};
  s21_decimal expected = {
      {0u, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

// Проверяем, что округление переносится последовательно через все три слова.
START_TEST(test_add_rounding_carry_through_all_three_words) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX - 1u, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {{6u, 0u, 0u, s21_decimal_flags(1, 0)}};
  s21_decimal expected = {{0u, 0u, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

// При точной половине нечётная мантисса увеличивается до чётной;
// здесь прибавление единицы проходит через все три слова.
START_TEST(test_add_rounding_tie_carry_through_all_three_words) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX - 1u, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {{5u, 0u, 0u, s21_decimal_flags(1, 0)}};
  s21_decimal expected = {{0u, 0u, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

// Та же цепочка переноса при сложении отрицательных чисел.
START_TEST(test_add_negative_rounding_carry_through_all_three_words) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX - 1u, s21_decimal_flags(0, 1)}};
  s21_decimal value_2 = {{6u, 0u, 0u, s21_decimal_flags(1, 1)}};
  s21_decimal expected = {{0u, 0u, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

// =========================================================================
// ДОПОЛНИТЕЛЬНЫЕ ПРОВЕРКИ ЗНАКОВ, МАСШТАБОВ И СТАРШИХ ЯЧЕЕК
// =========================================================================

START_TEST(test_add_negative_values_different_scales) {
  s21_decimal value_1 = {{123u, 0u, 0u, s21_decimal_flags(1, 1)}};
  s21_decimal value_2 = {{456u, 0u, 0u, s21_decimal_flags(2, 1)}};
  s21_decimal expected = {{1686u, 0u, 0u, s21_decimal_flags(2, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_opposite_values_cancel_different_scales) {
  s21_decimal value_1 = {{123u, 0u, 0u, s21_decimal_flags(1, 0)}};
  s21_decimal value_2 = {{1230u, 0u, 0u, s21_decimal_flags(2, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  ck_assert_uint_eq(result.bits[0], 0u);
  ck_assert_uint_eq(result.bits[1], 0u);
  ck_assert_uint_eq(result.bits[2], 0u);
  ck_assert_int_eq(s21_get_sign(result), 0);
}
END_TEST

START_TEST(test_add_one_and_minimum_scale_unit) {
  s21_decimal value_1 = {{1u, 0u, 0u, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {{1u, 0u, 0u, s21_decimal_flags(28, 0)}};
  s21_decimal expected = {
      {268435457u, 1042612833u, 542101086u, s21_decimal_flags(28, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

// После 28 делений остаётся MAX, а отброшенная часть меньше половины.
START_TEST(test_add_max_and_minimum_scale_unit_rounds_to_max) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {{1u, 0u, 0u, s21_decimal_flags(28, 0)}};
  s21_decimal expected = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

// MAX + 1 при scale=28 даёт 2^96; после деления на 10 остаток равен 6.
START_TEST(test_add_max_scale_28_plus_one_rounds_after_normalization) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(28, 0)}};
  s21_decimal value_2 = {{1u, 0u, 0u, s21_decimal_flags(28, 0)}};
  s21_decimal expected = {
      {2576980378u, 2576980377u, 429496729u, s21_decimal_flags(27, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

// Выравнивание MAX по scale=28 создаёт ненулевые старшие ячейки;
// сложение MAX в младших ячейках передаёт перенос в bits[3].
START_TEST(test_add_high_word_carry_after_scale_alignment_overflows) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(28, 0)}};
  s21_decimal expected = {{0u, 0u, 0u, 0u}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 1);
  assert_decimal_eq(result, expected);
}
END_TEST

// Проверяем вычитание 6-ячеечных мантисс: MAX - MAX / 10^28 округляется до MAX
// - 8.
START_TEST(test_add_high_word_subtraction_result_positive) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal value_2 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(28, 1)}};
  s21_decimal expected = {
      {4294967287u, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 0)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(test_add_high_word_subtraction_result_negative) {
  s21_decimal value_1 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(28, 0)}};
  s21_decimal value_2 = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal expected = {
      {4294967287u, UINT32_MAX, UINT32_MAX, s21_decimal_flags(0, 1)}};
  s21_decimal result = {{0u, 0u, 0u, 0u}};

  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  assert_decimal_eq(result, expected);
}
END_TEST

static void add_alignment_and_sign_edge_tests(TCase* tc) {
  tcase_add_test(tc, test_add_negative_values_different_scales);
  tcase_add_test(tc, test_add_opposite_values_cancel_different_scales);
  tcase_add_test(tc, test_add_one_and_minimum_scale_unit);
  tcase_add_test(tc, test_add_max_and_minimum_scale_unit_rounds_to_max);
  tcase_add_test(tc, test_add_max_scale_28_plus_one_rounds_after_normalization);
  tcase_add_test(tc, test_add_high_word_carry_after_scale_alignment_overflows);
  tcase_add_test(tc, test_add_high_word_subtraction_result_positive);
  tcase_add_test(tc, test_add_high_word_subtraction_result_negative);
}

// =========================================================================
// РЕГИСТРАЦИЯ ТЕСТОВ ОКРУГЛЕНИЯ
// =========================================================================

static void add_rounding_tests(TCase* tc) {
  tcase_add_test(tc, test_add_normalize_exact_sum);
  tcase_add_test(tc, test_add_max_plus_less_than_half_stays_max);
  tcase_add_test(tc, test_add_rounding_causes_positive_overflow);
  tcase_add_test(tc, test_add_rounding_causes_negative_overflow);
  tcase_add_test(tc, test_add_round_remainder_four);
  tcase_add_test(tc, test_add_round_half_to_even);
  tcase_add_test(tc, test_add_round_half_odd_to_even);
  tcase_add_test(tc, test_add_negative_rounding_normalization);
  tcase_add_test(tc,
                 test_add_negative_max_mantissa_half_rounding_extra_division);
  tcase_add_test(tc, test_add_round_remainder_six);
  tcase_add_test(tc, test_add_max_mantissa_half_rounding_extra_division);
  tcase_add_test(tc, test_add_sticky_bit_exact_half_even);
  tcase_add_test(tc, test_add_sticky_bit_exact_half_odd);
  tcase_add_test(tc, test_add_sticky_bit_greater_than_half);
  tcase_add_test(tc, test_add_sticky_bit_less_than_half);
  tcase_add_test(tc, test_add_max_remainder_four_keeps_scale);
  tcase_add_test(tc, test_add_max_remainder_six_extra_division);
  tcase_add_test(tc, test_add_max_remainder_five_sticky_extra_division);
  tcase_add_test(tc, test_add_negative_max_remainder_six_extra_division);
  tcase_add_test(tc,
                 test_add_negative_max_remainder_five_sticky_extra_division);
  tcase_add_test(tc, test_add_max_plus_six_tenths_overflow_positive);
  tcase_add_test(tc, test_add_max_plus_six_tenths_overflow_negative);
  tcase_add_test(tc, test_add_two_positive_max_values_scale_28);
  tcase_add_test(tc, test_add_two_negative_max_values_scale_28);
  tcase_add_test(tc, test_add_rounding_carry_from_low_to_middle);
  tcase_add_test(tc, test_add_rounding_carry_through_all_three_words);
  tcase_add_test(tc, test_add_rounding_tie_carry_through_all_three_words);
  tcase_add_test(tc, test_add_negative_rounding_carry_through_all_three_words);
}

// =========================================================================
// ФУНКЦИЯ СБОРКИ SUITE
// =========================================================================

Suite* s21_add_suite(void) {
  Suite* s = suite_create("s21_add_suite");
  TCase* tc_core = tcase_create("Add_Tests");

  tcase_add_test(tc_core, test_add_positive_integers);
  tcase_add_test(tc_core, test_add_negative_integers);
  tcase_add_test(tc_core, test_add_positive_fractions);

  tcase_add_test(tc_core, test_add_different_scales);
  tcase_add_test(tc_core, test_add_different_scales_reverse_order);
  tcase_add_test(tc_core, test_add_scale_28);
  tcase_add_test(tc_core, test_add_negative_scale_28);
  tcase_add_test(tc_core, test_add_zero_with_value);
  tcase_add_test(tc_core, test_add_scale_28_zero_and_integer);
  tcase_add_test(tc_core, test_add_large_scale_alignment_and_normalization);
  tcase_add_test(tc_core, test_add_result_aliases_first_operand);
  tcase_add_test(tc_core, test_add_result_aliases_second_operand);

  tcase_add_test(tc_core, test_add_carry_from_low_to_middle);
  tcase_add_test(tc_core, test_add_carry_from_middle_to_high);
  tcase_add_test(tc_core, test_add_carry_through_all_three_words);

  tcase_add_test(tc_core, test_add_positive_and_negative_result_positive);
  tcase_add_test(tc_core, test_add_positive_and_negative_result_negative);
  tcase_add_test(tc_core, test_add_negative_and_positive_result_positive);
  tcase_add_test(tc_core, test_add_negative_and_positive_result_negative);
  tcase_add_test(tc_core, test_add_opposite_values_cancel);
  tcase_add_test(tc_core, test_add_opposite_signs_with_different_scales);
  tcase_add_test(tc_core,
                 test_add_negative_opposite_signs_with_different_scales);

  tcase_add_test(tc_core, test_add_max_with_zero);
  tcase_add_test(tc_core, test_add_positive_overflow_max_plus_one);
  tcase_add_test(tc_core, test_add_negative_overflow_max_plus_one);
  tcase_add_test(tc_core, test_add_two_positive_max_values_overflow);
  tcase_add_test(tc_core, test_add_two_negative_max_values_overflow);
  tcase_add_test(tc_core, test_add_positive_max_and_negative_max_cancel);

  add_rounding_tests(tc_core);
  add_alignment_and_sign_edge_tests(tc_core);

  suite_add_tcase(s, tc_core);
  return s;
}
