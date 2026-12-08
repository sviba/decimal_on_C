#include "s21_tests.h"

/* ======================================================================== */
/* 1. Базовые целые числа, знаки и нули                                     */
/* ======================================================================== */

START_TEST(test_from_int_to_decimal_zero) {
  s21_decimal dst = {{111, 222, 333, 444}};

  int error = s21_from_int_to_decimal(0, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[1], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[2], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[3], 0u);
}
END_TEST

START_TEST(test_from_int_to_decimal_positive_one) {
  s21_decimal dst = {{0, 0, 0, 0}};

  int error = s21_from_int_to_decimal(1, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], 1u);
  ck_assert_uint_eq((uint32_t)dst.bits[1], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[2], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[3], 0u);
}
END_TEST

START_TEST(test_from_int_to_decimal_negative_one) {
  s21_decimal dst = {{0, 0, 0, 0}};

  int error = s21_from_int_to_decimal(-1, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], 1u);
  ck_assert_uint_eq((uint32_t)dst.bits[1], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[2], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[3], UINT32_C(0x80000000));
}
END_TEST

START_TEST(test_from_int_to_decimal_positive_number) {
  s21_decimal dst = {{0, 0, 0, 0}};

  int error = s21_from_int_to_decimal(123456789, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], 123456789u);
  ck_assert_uint_eq((uint32_t)dst.bits[1], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[2], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[3], 0u);
}
END_TEST

START_TEST(test_from_int_to_decimal_negative_number) {
  s21_decimal dst = {{0, 0, 0, 0}};

  int error = s21_from_int_to_decimal(-123456789, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], 123456789u);
  ck_assert_uint_eq((uint32_t)dst.bits[1], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[2], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[3], UINT32_C(0x80000000));
}
END_TEST

/* ======================================================================== */
/* 2. Граничные значения типа int                                           */
/* ======================================================================== */

START_TEST(test_from_int_to_decimal_int_max) {
  s21_decimal dst = {{0, 0, 0, 0}};

  int error = s21_from_int_to_decimal(INT_MAX, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], (uint32_t)INT_MAX);
  ck_assert_uint_eq((uint32_t)dst.bits[1], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[2], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[3], 0u);
}
END_TEST

START_TEST(test_from_int_to_decimal_int_max_minus_one) {
  s21_decimal dst = {{0, 0, 0, 0}};

  int error = s21_from_int_to_decimal(INT_MAX - 1, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], (uint32_t)(INT_MAX - 1));
  ck_assert_uint_eq((uint32_t)dst.bits[1], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[2], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[3], 0u);
}
END_TEST

START_TEST(test_from_int_to_decimal_int_min) {
  s21_decimal dst = {{0, 0, 0, 0}};

  int error = s21_from_int_to_decimal(INT_MIN, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], UINT32_C(0x80000000));
  ck_assert_uint_eq((uint32_t)dst.bits[1], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[2], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[3], UINT32_C(0x80000000));
}
END_TEST

START_TEST(test_from_int_to_decimal_int_min_plus_one) {
  s21_decimal dst = {{0, 0, 0, 0}};

  int error = s21_from_int_to_decimal(INT_MIN + 1, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], UINT32_C(0x7FFFFFFF));
  ck_assert_uint_eq((uint32_t)dst.bits[1], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[2], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[3], UINT32_C(0x80000000));
}
END_TEST

/* ======================================================================== */
/* 3. Проверка повторной записи в структуру                                 */
/* ======================================================================== */

START_TEST(test_from_int_to_decimal_overwrite_destination) {
  s21_decimal dst = {{111, 222, 333, 444}};

  int error = s21_from_int_to_decimal(-42, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], 42u);
  ck_assert_uint_eq((uint32_t)dst.bits[1], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[2], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[3], UINT32_C(0x80000000));
}
END_TEST

/* ======================================================================== */
/* 4. Проверка некорректных указателей                                      */
/* ======================================================================== */

START_TEST(test_from_int_to_decimal_null) {
  int error = s21_from_int_to_decimal(123, NULL);

  ck_assert_int_eq(error, 1);
}
END_TEST

/* ======================================================================== */
/* Регистрация тестового набора                                             */
/* ======================================================================== */

Suite* s21_from_int_to_decimal_suite(void) {
  Suite* s = suite_create("s21_from_int_to_decimal_suite");
  TCase* tc_core = tcase_create("Int_to_Decimal_Comprehensive");

  tcase_add_test(tc_core, test_from_int_to_decimal_zero);
  tcase_add_test(tc_core, test_from_int_to_decimal_positive_one);
  tcase_add_test(tc_core, test_from_int_to_decimal_negative_one);
  tcase_add_test(tc_core, test_from_int_to_decimal_positive_number);
  tcase_add_test(tc_core, test_from_int_to_decimal_negative_number);

  tcase_add_test(tc_core, test_from_int_to_decimal_int_max);
  tcase_add_test(tc_core, test_from_int_to_decimal_int_max_minus_one);
  tcase_add_test(tc_core, test_from_int_to_decimal_int_min);
  tcase_add_test(tc_core, test_from_int_to_decimal_int_min_plus_one);

  tcase_add_test(tc_core, test_from_int_to_decimal_overwrite_destination);

  tcase_add_test(tc_core, test_from_int_to_decimal_null);

  suite_add_tcase(s, tc_core);
  return s;
}