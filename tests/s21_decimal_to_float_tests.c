#include "s21_tests.h"

/* ======================================================================== */
/* 1. Базовые целые числа, знаки и нули                                     */
/* ======================================================================== */

START_TEST(test_decimal_zero) {
  s21_decimal src = {{0u, 0u, 0u, 0u}};
  float dst = 123.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 0.0f);
  ck_assert_int_eq(signbit(dst), 0);
}
END_TEST

START_TEST(test_decimal_negative_zero) {
  s21_decimal src = {{0u, 0u, 0u, UINT32_C(0x80000000)}};
  float dst = 123.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, -0.0f);
  ck_assert_int_ne(signbit(dst), 0);
}
END_TEST

START_TEST(test_decimal_one) {
  s21_decimal src = {{1u, 0u, 0u, 0u}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 1.0f);
}
END_TEST

START_TEST(test_decimal_positive_integer) {
  s21_decimal src = {{123456u, 0u, 0u, 0u}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 123456.0f);
}
END_TEST

START_TEST(test_decimal_negative_integer) {
  s21_decimal src = {{999u, 0u, 0u, UINT32_C(0x80000000)}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, -999.0f);
}
END_TEST

START_TEST(test_decimal_integer_with_many_digits) {
  s21_decimal src = {{123456789u, 0u, 0u, 0u}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 123456789.0f);
}
END_TEST

/* ======================================================================== */
/* 2. Масштабы (коэффициенты scale) и дробные значения                      */
/* ======================================================================== */

START_TEST(test_decimal_scale_one) {
  s21_decimal src = {{123u, 0u, 0u, s21_decimal_flags(1, 0)}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 12.3f);
}
END_TEST

START_TEST(test_decimal_scale_two) {
  s21_decimal src = {{12345u, 0u, 0u, s21_decimal_flags(2, 0)}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 123.45f);
}
END_TEST

START_TEST(test_decimal_negative_fraction) {
  s21_decimal src = {{12345u, 0u, 0u, s21_decimal_flags(2, 1)}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, -123.45f);
}
END_TEST

START_TEST(test_decimal_exact_binary_fraction_half) {
  s21_decimal src = {{5u, 0u, 0u, s21_decimal_flags(1, 0)}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 0.5f);
}
END_TEST

START_TEST(test_decimal_exact_binary_fraction_one_eighth) {
  s21_decimal src = {{125u, 0u, 0u, s21_decimal_flags(3, 0)}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 0.125f);
}
END_TEST

START_TEST(test_decimal_scale_six) {
  s21_decimal src = {{1234567u, 0u, 0u, s21_decimal_flags(6, 0)}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 1.234567f);
}
END_TEST

START_TEST(test_decimal_scale_seven_small_fraction) {
  s21_decimal src = {{123u, 0u, 0u, s21_decimal_flags(7, 0)}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 0.0000123f);
}
END_TEST

START_TEST(test_decimal_scale_26) {
  s21_decimal src = {{1234567u, 0u, 0u, s21_decimal_flags(26, 0)}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 1.234567e-20f);
}
END_TEST

START_TEST(test_decimal_scale_28_minimum_nonzero) {
  s21_decimal src = {{1u, 0u, 0u, s21_decimal_flags(28, 0)}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 1.0e-28f);
}
END_TEST

START_TEST(test_decimal_scale_28_maximum_coefficient) {
  s21_decimal src = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, s21_decimal_flags(28, 0)}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 7.9228163f);
}
END_TEST

/* ======================================================================== */
/* 3. Младшая, средняя и старшая ячейки мантиссы                            */
/* ======================================================================== */

START_TEST(test_decimal_low_word_all_bits_set) {
  s21_decimal src = {{UINT32_MAX, 0u, 0u, 0u}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  /* Число 4294967295 при переводе во float округляется до 2^32 в формате
   * binary32. */
  ck_assert_float_eq(dst, ldexpf(1.0f, 32));
}
END_TEST

START_TEST(test_decimal_middle_word_only) {
  s21_decimal src = {{0u, 1u, 0u, 0u}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, ldexpf(1.0f, 32));
}
END_TEST

START_TEST(test_decimal_middle_word_high_value) {
  s21_decimal src = {{0u, UINT32_C(0x40000000), 0u, 0u}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, ldexpf(1.0f, 62));
}
END_TEST

START_TEST(test_decimal_high_word_only) {
  s21_decimal src = {{0u, 0u, 1u, 0u}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, ldexpf(1.0f, 64));
}
END_TEST

START_TEST(s21_decimal_to_float_scaled_high_word) {
  s21_decimal src = {{0u, 0u, 10u, 1u << 16}};
  float dst = 0.0f;
  ck_assert_int_eq(s21_from_decimal_to_float(src, &dst), 0);
  ck_assert_float_eq(dst, 0x1p64f);
}
END_TEST

START_TEST(test_decimal_middle_and_high_words) {
  /* 2^64 + 2^62 = 5 * 2^62, это значение во float можно закодировать абсолютно
   * точно. */
  s21_decimal src = {{0u, UINT32_C(0x40000000), 1u, 0u}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 5.0f * ldexpf(1.0f, 62));
}
END_TEST

START_TEST(test_decimal_high_word_top_bit) {
  s21_decimal src = {{0u, 0u, UINT32_C(0x80000000), 0u}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, ldexpf(1.0f, 95));
}
END_TEST

START_TEST(test_decimal_maximum_96_bit_coefficient) {
  s21_decimal src = {{UINT32_MAX, UINT32_MAX, UINT32_MAX, 0u}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  /* Максимальное число мантиссы (2^96 - 1) при переводе во float округляется до
   * 2^96. */
  ck_assert_float_eq(dst, ldexpf(1.0f, 96));
}
END_TEST

START_TEST(test_decimal_negative_maximum_96_bit_coefficient) {
  s21_decimal src = {
      {UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_C(0x80000000)}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, -ldexpf(1.0f, 96));
}
END_TEST

/* ======================================================================== */
/* 4. Точность типа float и правила округления                              */
/* ======================================================================== */
START_TEST(test_decimal_float_precision_rounds_16777217) {
  s21_decimal src = {{16777217u, 0u, 0u, 0u}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 16777216.0f);
}
END_TEST

START_TEST(test_decimal_float_precision_rounds_16777219) {
  s21_decimal src = {{16777219u, 0u, 0u, 0u}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 16777220.0f);
}
END_TEST

START_TEST(test_decimal_precision_many_significant_digits) {
  s21_decimal src = {{123456789u, 0u, 0u, s21_decimal_flags(8, 0)}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 1.23456789f);
}
END_TEST

/* ======================================================================== */
/* 5. Корректные знаки и границы масштаба (scale)                           */
/* ======================================================================== */

START_TEST(test_decimal_scale_zero_with_negative_sign) {
  s21_decimal src = {{42u, 0u, 0u, UINT32_C(0x80000000)}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, -42.0f);
}
END_TEST

START_TEST(test_decimal_scale_27) {
  s21_decimal src = {{1u, 0u, 0u, s21_decimal_flags(27, 0)}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 1.0e-27f);
}
END_TEST

/* ======================================================================== */
/* 6. Некорректные указатели и поврежденные метаданные                      */
/* ======================================================================== */

START_TEST(test_decimal_to_float_null_destination) {
  s21_decimal src = {{12345u, 0u, 0u, s21_decimal_flags(2, 0)}};
  int error = s21_from_decimal_to_float(src, NULL);

  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_decimal_invalid_scale_29) {
  s21_decimal src = {{1u, 0u, 0u, s21_decimal_flags(29, 0)}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_decimal_invalid_scale_30_negative_zero) {
  s21_decimal src = {{0u, 0u, 0u, UINT32_C(0x801E0000)}};
  float dst = 1.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_decimal_invalid_scale_35) {
  s21_decimal src = {{1u, 0u, 0u, UINT32_C(0x00230000)}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_decimal_invalid_scale_255) {
  s21_decimal src = {{1u, 0u, 0u, UINT32_C(0x00FF0000)}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_decimal_reserved_metadata_bit_24) {
  s21_decimal src = {{1u, 0u, 0u, UINT32_C(0x01000000)}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_decimal_reserved_metadata_low_bit) {
  s21_decimal src = {{1u, 0u, 0u, UINT32_C(0x00000001)}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_decimal_all_metadata_bits_set) {
  s21_decimal src = {{555u, 0u, 0u, UINT32_MAX}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_rounding_just_above_midpoint) {
  // Оригинальные, сложнейшие биты регрессионного теста твоего коллеги
  s21_decimal src = {{0x35026111u, 0x8df3609fu, 0x204fce7eu, 0x001C0000u}};
  float dst = 0.0f;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  // Теперь наш целочисленный калькулятор поймает остаток и выдаст 1.0f + 1 ULP!
  ck_assert(dst == nextafterf(1.0f, INFINITY));
}
END_TEST

/* ======================================================================== */
/* Регистрация тестового набора                                             */
/* ======================================================================== */

Suite* s21_decimal_to_float_suite(void) {
  Suite* s = suite_create("s21_from_decimal_to_float_suite");
  TCase* tc_core = tcase_create("Decimal_to_Float_Comprehensive");

  tcase_add_test(tc_core, test_decimal_zero);
  tcase_add_test(tc_core, test_decimal_negative_zero);
  tcase_add_test(tc_core, test_decimal_one);
  tcase_add_test(tc_core, test_decimal_positive_integer);
  tcase_add_test(tc_core, test_decimal_negative_integer);
  tcase_add_test(tc_core, test_decimal_integer_with_many_digits);
  tcase_add_test(tc_core, test_decimal_scale_one);
  tcase_add_test(tc_core, test_decimal_scale_two);
  tcase_add_test(tc_core, test_decimal_negative_fraction);
  tcase_add_test(tc_core, test_decimal_exact_binary_fraction_half);
  tcase_add_test(tc_core, test_decimal_exact_binary_fraction_one_eighth);
  tcase_add_test(tc_core, test_decimal_scale_six);
  tcase_add_test(tc_core, test_decimal_scale_seven_small_fraction);
  tcase_add_test(tc_core, test_decimal_scale_26);
  tcase_add_test(tc_core, test_decimal_scale_28_minimum_nonzero);
  tcase_add_test(tc_core, test_decimal_scale_28_maximum_coefficient);
  tcase_add_test(tc_core, test_decimal_low_word_all_bits_set);
  tcase_add_test(tc_core, test_decimal_middle_word_only);
  tcase_add_test(tc_core, test_decimal_middle_word_high_value);
  tcase_add_test(tc_core, test_decimal_high_word_only);
  tcase_add_test(tc_core, s21_decimal_to_float_scaled_high_word);
  tcase_add_test(tc_core, test_decimal_middle_and_high_words);
  tcase_add_test(tc_core, test_decimal_high_word_top_bit);
  tcase_add_test(tc_core, test_decimal_maximum_96_bit_coefficient);
  tcase_add_test(tc_core, test_decimal_negative_maximum_96_bit_coefficient);
  tcase_add_test(tc_core, test_decimal_float_precision_rounds_16777217);
  tcase_add_test(tc_core, test_decimal_float_precision_rounds_16777219);
  tcase_add_test(tc_core, test_decimal_precision_many_significant_digits);
  tcase_add_test(tc_core, test_decimal_scale_zero_with_negative_sign);
  tcase_add_test(tc_core, test_decimal_scale_27);
  tcase_add_test(tc_core, test_decimal_to_float_null_destination);
  tcase_add_test(tc_core, test_decimal_invalid_scale_29);
  tcase_add_test(tc_core, test_decimal_invalid_scale_30_negative_zero);
  tcase_add_test(tc_core, test_decimal_invalid_scale_35);
  tcase_add_test(tc_core, test_decimal_invalid_scale_255);
  tcase_add_test(tc_core, test_decimal_reserved_metadata_bit_24);
  tcase_add_test(tc_core, test_decimal_reserved_metadata_low_bit);
  tcase_add_test(tc_core, test_decimal_all_metadata_bits_set);
  tcase_add_test(tc_core, test_rounding_just_above_midpoint);

  suite_add_tcase(s, tc_core);
  return s;
}
