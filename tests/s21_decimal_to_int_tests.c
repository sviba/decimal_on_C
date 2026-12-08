#include "s21_tests.h"

/* ======================================================================== */
/* 1. Базовые целые числа, знаки и нули                                     */
/* ======================================================================== */

START_TEST(test_from_decimal_to_int_zero) {
  s21_decimal src = {{0, 0, 0, 0}};
  int dst = 123;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, 0);
}
END_TEST

START_TEST(test_from_decimal_to_int_positive_one) {
  s21_decimal src = {{1, 0, 0, 0}};
  int dst = 0;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, 1);
}
END_TEST

START_TEST(test_from_decimal_to_int_negative_one) {
  s21_decimal src = {{1, 0, 0, INT_MIN}};
  int dst = 0;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, -1);
}
END_TEST

START_TEST(test_from_decimal_to_int_positive_number) {
  s21_decimal src = {{123456789, 0, 0, 0}};
  int dst = 0;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, 123456789);
}
END_TEST

START_TEST(test_from_decimal_to_int_negative_number) {
  s21_decimal src = {{123456789, 0, 0, INT_MIN}};
  int dst = 0;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, -123456789);
}
END_TEST

START_TEST(test_from_decimal_to_int_negative_zero) {
  s21_decimal src = {{0, 0, 0, INT_MIN}};
  int dst = 123;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, 0);
}
END_TEST

/* ======================================================================== */
/* 2. Дробные числа и проверка scale                                        */
/* ======================================================================== */

START_TEST(test_from_decimal_to_int_positive_fraction) {
  s21_decimal src = {{12345, 0, 0, (2 << 16)}};
  int dst = 0;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, 123);
}
END_TEST

START_TEST(test_from_decimal_to_int_negative_fraction) {
  s21_decimal src = {{12345, 0, 0, INT_MIN + (2 << 16)}};
  int dst = 0;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, -123);
}
END_TEST

START_TEST(test_from_decimal_to_int_positive_fraction_less_than_one) {
  s21_decimal src = {{99, 0, 0, (2 << 16)}};
  int dst = 123;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, 0);
}
END_TEST

START_TEST(test_from_decimal_to_int_negative_fraction_less_than_one) {
  s21_decimal src = {{99, 0, 0, INT_MIN + (2 << 16)}};
  int dst = 123;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, 0);
}
END_TEST

START_TEST(test_from_decimal_to_int_scale_three) {
  s21_decimal src = {{123456789, 0, 0, (3 << 16)}};
  int dst = 0;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, 123456);
}
END_TEST

START_TEST(test_from_decimal_to_int_max_scale) {
  s21_decimal src = {{1, 0, 0, (28 << 16)}};
  int dst = 123;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, 0);
}
END_TEST

START_TEST(test_from_decimal_to_int_negative_zero_max_scale) {
  s21_decimal src = {{0, 0, 0, INT_MIN + (28 << 16)}};
  int dst = 123;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, 0);
}
END_TEST

/* ======================================================================== */
/* 3. Граничные значения типа int                                           */
/* ======================================================================== */

START_TEST(test_from_decimal_to_int_int_max) {
  s21_decimal src = {{INT_MAX, 0, 0, 0}};
  int dst = 0;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, INT_MAX);
}
END_TEST

START_TEST(test_from_decimal_to_int_int_min) {
  s21_decimal src = {{INT_MIN, 0, 0, INT_MIN}};
  int dst = 0;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, INT_MIN);
}
END_TEST

START_TEST(test_from_decimal_to_int_positive_overflow) {
  s21_decimal src = {{INT_MIN, 0, 0, 0}};
  int dst = 777;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 1);
  ck_assert_int_eq(dst, 777);
}
END_TEST

START_TEST(test_from_decimal_to_int_negative_overflow) {
  s21_decimal src = {{INT_MIN + 1, 0, 0, INT_MIN}};
  int dst = 777;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 1);
  ck_assert_int_eq(dst, 777);
}
END_TEST

START_TEST(test_from_decimal_to_int_positive_uint32_max) {
  s21_decimal src = {{-1, 0, 0, 0}};
  int dst = 777;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 1);
  ck_assert_int_eq(dst, 777);
}
END_TEST

START_TEST(test_from_decimal_to_int_negative_uint32_max) {
  s21_decimal src = {{-1, 0, 0, INT_MIN}};
  int dst = 777;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 1);
  ck_assert_int_eq(dst, 777);
}
END_TEST

/* ======================================================================== */
/* 4. Граничные значения после отбрасывания дробной части                   */
/* ======================================================================== */

START_TEST(test_from_decimal_to_int_positive_max_after_truncation) {
  s21_decimal src = {{-1, 4, 0, (1 << 16)}};
  int dst = 0;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, INT_MAX);
}
END_TEST

START_TEST(test_from_decimal_to_int_negative_min_after_truncation) {
  s21_decimal src = {{9, 5, 0, INT_MIN + (1 << 16)}};
  int dst = 0;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, INT_MIN);
}
END_TEST

START_TEST(test_from_decimal_to_int_positive_overflow_after_truncation) {
  s21_decimal src = {{0, 5, 0, (1 << 16)}};
  int dst = 777;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 1);
  ck_assert_int_eq(dst, 777);
}
END_TEST

START_TEST(test_from_decimal_to_int_negative_overflow_after_truncation) {
  s21_decimal src = {{10, 5, 0, INT_MIN + (1 << 16)}};
  int dst = 777;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 1);
  ck_assert_int_eq(dst, 777);
}
END_TEST

START_TEST(test_from_decimal_to_int_positive_max_scale_two) {
  s21_decimal src = {{-1, 49, 0, (2 << 16)}};
  int dst = 0;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, INT_MAX);
}
END_TEST

START_TEST(test_from_decimal_to_int_negative_min_scale_two) {
  s21_decimal src = {{99, 50, 0, INT_MIN + (2 << 16)}};
  int dst = 0;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, INT_MIN);
}
END_TEST

/* ======================================================================== */
/* 5. Проверка нескольких ячеек мантиссы                                   */
/* ======================================================================== */

START_TEST(test_from_decimal_to_int_middle_bits_with_scale) {
  s21_decimal src = {{0, 1, 0, (1 << 16)}};
  int dst = 0;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, 429496729);
}
END_TEST

START_TEST(test_from_decimal_to_int_high_bits_with_scale) {
  s21_decimal src = {{0, 0, 1, (10 << 16)}};
  int dst = 0;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, 1844674407);
}
END_TEST

START_TEST(test_from_decimal_to_int_max_96bit_mantissa_with_scale) {
  s21_decimal src = {{-1, -1, -1, (28 << 16)}};
  int dst = 0;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, 7);
}
END_TEST

START_TEST(test_from_decimal_to_int_middle_bits_overflow) {
  s21_decimal src = {{0, 1, 0, 0}};
  int dst = 777;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 1);
  ck_assert_int_eq(dst, 777);
}
END_TEST

START_TEST(test_from_decimal_to_int_high_bits_overflow) {
  s21_decimal src = {{0, 0, 1, 0}};
  int dst = 777;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 1);
  ck_assert_int_eq(dst, 777);
}
END_TEST

START_TEST(test_from_decimal_to_int_max_96bit_scale_27) {
  s21_decimal src = {{-1, -1, -1, (27 << 16)}};
  int dst = 0;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, 79);
}
END_TEST

START_TEST(test_from_decimal_to_int_negative_max_96bit_with_scale) {
  s21_decimal src = {{-1, -1, -1, INT_MIN + (28 << 16)}};
  int dst = 0;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, -7);
}
END_TEST

/* ======================================================================== */
/* 6. Проверка некорректного scale                                          */
/* ======================================================================== */

START_TEST(test_from_decimal_to_int_invalid_scale_29) {
  s21_decimal src = {{123, 0, 0, (29 << 16)}};
  int dst = 777;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 1);
  ck_assert_int_eq(dst, 777);
}
END_TEST

START_TEST(test_from_decimal_to_int_invalid_scale_255) {
  s21_decimal src = {{123, 0, 0, (255 << 16)}};
  int dst = 777;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 1);
  ck_assert_int_eq(dst, 777);
}
END_TEST

/* ======================================================================== */
/* 7. Проверка зарезервированных битов                                      */
/* ======================================================================== */

START_TEST(test_from_decimal_to_int_reserved_bit_0) {
  s21_decimal src = {{123, 0, 0, 0x00000001}};
  int dst = 777;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 1);
  ck_assert_int_eq(dst, 777);
}
END_TEST

START_TEST(test_from_decimal_to_int_reserved_bit_15) {
  s21_decimal src = {{123, 0, 0, 0x00008000}};
  int dst = 777;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 1);
  ck_assert_int_eq(dst, 777);
}
END_TEST

START_TEST(test_from_decimal_to_int_reserved_bit_24) {
  s21_decimal src = {{123, 0, 0, 0x01000000}};
  int dst = 777;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 1);
  ck_assert_int_eq(dst, 777);
}
END_TEST

START_TEST(test_from_decimal_to_int_reserved_bit_30) {
  s21_decimal src = {{123, 0, 0, 0x40000000}};
  int dst = 777;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 1);
  ck_assert_int_eq(dst, 777);
}
END_TEST

START_TEST(test_from_decimal_to_int_reserved_bit_with_negative_sign) {
  s21_decimal src = {{123, 0, 0, INT_MIN + 1}};
  int dst = 777;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 1);
  ck_assert_int_eq(dst, 777);
}
END_TEST

/* ======================================================================== */
/* 8. Проверка повторной записи и некорректных указателей                   */
/* ======================================================================== */

START_TEST(test_from_decimal_to_int_overwrite_destination) {
  s21_decimal src = {{42, 0, 0, INT_MIN}};
  int dst = 12345;

  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, -42);
}
END_TEST

START_TEST(test_from_decimal_to_int_null) {
  s21_decimal src = {{123, 0, 0, 0}};

  int error = s21_from_decimal_to_int(src, NULL);

  ck_assert_int_eq(error, 1);
}
END_TEST

/* ======================================================================== */
/* Регистрация тестового набора                                             */
/* ======================================================================== */

static void s21_add_decimal_to_int_value_tests(TCase* tc_core) {
  /* 1. Базовые целые числа, знаки и нули */
  tcase_add_test(tc_core, test_from_decimal_to_int_zero);
  tcase_add_test(tc_core, test_from_decimal_to_int_positive_one);
  tcase_add_test(tc_core, test_from_decimal_to_int_negative_one);
  tcase_add_test(tc_core, test_from_decimal_to_int_positive_number);
  tcase_add_test(tc_core, test_from_decimal_to_int_negative_number);
  tcase_add_test(tc_core, test_from_decimal_to_int_negative_zero);

  /* 2. Дробные числа и scale */
  tcase_add_test(tc_core, test_from_decimal_to_int_positive_fraction);
  tcase_add_test(tc_core, test_from_decimal_to_int_negative_fraction);
  tcase_add_test(tc_core,
                 test_from_decimal_to_int_positive_fraction_less_than_one);
  tcase_add_test(tc_core,
                 test_from_decimal_to_int_negative_fraction_less_than_one);
  tcase_add_test(tc_core, test_from_decimal_to_int_scale_three);
  tcase_add_test(tc_core, test_from_decimal_to_int_max_scale);
  tcase_add_test(tc_core, test_from_decimal_to_int_negative_zero_max_scale);
}

static void s21_add_decimal_to_int_limit_tests(TCase* tc_core) {
  /* 3. Граничные значения типа int */
  tcase_add_test(tc_core, test_from_decimal_to_int_int_max);
  tcase_add_test(tc_core, test_from_decimal_to_int_int_min);
  tcase_add_test(tc_core, test_from_decimal_to_int_positive_overflow);
  tcase_add_test(tc_core, test_from_decimal_to_int_negative_overflow);
  tcase_add_test(tc_core, test_from_decimal_to_int_positive_uint32_max);
  tcase_add_test(tc_core, test_from_decimal_to_int_negative_uint32_max);

  /* 4. Границы после отбрасывания дробной части */
  tcase_add_test(tc_core,
                 test_from_decimal_to_int_positive_max_after_truncation);
  tcase_add_test(tc_core,
                 test_from_decimal_to_int_negative_min_after_truncation);
  tcase_add_test(tc_core,
                 test_from_decimal_to_int_positive_overflow_after_truncation);
  tcase_add_test(tc_core,
                 test_from_decimal_to_int_negative_overflow_after_truncation);
  tcase_add_test(tc_core, test_from_decimal_to_int_positive_max_scale_two);
  tcase_add_test(tc_core, test_from_decimal_to_int_negative_min_scale_two);

  /* 5. Проверка нескольких ячеек мантиссы */
  tcase_add_test(tc_core, test_from_decimal_to_int_middle_bits_with_scale);
  tcase_add_test(tc_core, test_from_decimal_to_int_high_bits_with_scale);
  tcase_add_test(tc_core,
                 test_from_decimal_to_int_max_96bit_mantissa_with_scale);
  tcase_add_test(tc_core, test_from_decimal_to_int_middle_bits_overflow);
  tcase_add_test(tc_core, test_from_decimal_to_int_high_bits_overflow);
  tcase_add_test(tc_core, test_from_decimal_to_int_max_96bit_scale_27);
  tcase_add_test(tc_core,
                 test_from_decimal_to_int_negative_max_96bit_with_scale);
}

static void s21_add_decimal_to_int_argument_tests(TCase* tc_core) {
  /* 6. Проверка некорректного scale */
  tcase_add_test(tc_core, test_from_decimal_to_int_invalid_scale_29);
  tcase_add_test(tc_core, test_from_decimal_to_int_invalid_scale_255);

  /* 7. Проверка зарезервированных битов */
  tcase_add_test(tc_core, test_from_decimal_to_int_reserved_bit_0);
  tcase_add_test(tc_core, test_from_decimal_to_int_reserved_bit_15);
  tcase_add_test(tc_core, test_from_decimal_to_int_reserved_bit_24);
  tcase_add_test(tc_core, test_from_decimal_to_int_reserved_bit_30);
  tcase_add_test(tc_core,
                 test_from_decimal_to_int_reserved_bit_with_negative_sign);

  /* 8. Повторная запись и некорректные указатели */
  tcase_add_test(tc_core, test_from_decimal_to_int_overwrite_destination);
  tcase_add_test(tc_core, test_from_decimal_to_int_null);
}

Suite* s21_from_decimal_to_int_suite(void) {
  Suite* s = suite_create("s21_from_decimal_to_int_suite");
  TCase* tc_core = tcase_create("Decimal_to_Int_Comprehensive");

  s21_add_decimal_to_int_value_tests(tc_core);
  s21_add_decimal_to_int_limit_tests(tc_core);
  s21_add_decimal_to_int_argument_tests(tc_core);
  suite_add_tcase(s, tc_core);

  return s;
}