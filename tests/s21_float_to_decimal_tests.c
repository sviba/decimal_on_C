#include "s21_tests.h"

static void assert_decimal_is_zero(s21_decimal value) {
  ck_assert_uint_eq((uint32_t)value.bits[0], 0u);
  ck_assert_uint_eq((uint32_t)value.bits[1], 0u);
  ck_assert_uint_eq((uint32_t)value.bits[2], 0u);
  ck_assert_uint_eq((uint32_t)value.bits[3], 0u);
}

// =========================================================================
// БЛОК 1: БАЗОВЫЕ ТЕСТЫ (ЦЕЛЫЕ ЧИСЛА И ПРОСТЫЕ ДРОБИ)
// =========================================================================

START_TEST(test_normal_positive) {
  s21_decimal dst;
  float src = 123.45f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq(dst.bits[0], 12345);
  ck_assert_int_eq(s21_get_sign(dst), 0);
  ck_assert_int_eq(s21_get_scale(dst), 2);
}
END_TEST

START_TEST(test_normal_negative) {
  s21_decimal dst;
  float src = -123.45f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq(dst.bits[0], 12345);
  ck_assert_int_eq(s21_get_sign(dst), 1);
  ck_assert_int_eq(s21_get_scale(dst), 2);
}
END_TEST

START_TEST(test_pure_int) {
  s21_decimal dst;
  float src = 789.0f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq(dst.bits[0], 789);
  ck_assert_int_eq(s21_get_sign(dst), 0);
  ck_assert_int_eq(s21_get_scale(dst), 0);
}
END_TEST

START_TEST(test_pure_int_negative) {
  s21_decimal dst;
  float src = -999.0f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq(dst.bits[0], 999);
  ck_assert_int_eq(s21_get_sign(dst), 1);
  ck_assert_int_eq(s21_get_scale(dst), 0);
}
END_TEST

START_TEST(test_10000) {
  s21_decimal dst;
  float src = 10000.0f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq(dst.bits[0], 10000);
  ck_assert_int_eq(s21_get_sign(dst), 0);
  ck_assert_int_eq(s21_get_scale(dst), 0);
}
END_TEST

START_TEST(test_large_float) {
  s21_decimal dst;
  float src = 5000000000.0f;  // 5 миллиардов
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq(dst.bits[0], 705032704);
  ck_assert_uint_eq(dst.bits[1], 1);
  ck_assert_uint_eq(dst.bits[2], 0);
  ck_assert_int_eq(s21_get_sign(dst), 0);
  ck_assert_int_eq(s21_get_scale(dst), 0);
}
END_TEST

// =========================================================================
// БЛОК 2: РАБОТА С НУЛЯМИ
// =========================================================================

START_TEST(test_zero) {
  s21_decimal dst;
  float src = 0.0f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  assert_decimal_is_zero(dst);
  ck_assert_int_eq(s21_get_sign(dst), 0);
  ck_assert_int_eq(s21_get_scale(dst), 0);
}
END_TEST

START_TEST(test_minus_zero) {
  s21_decimal dst;
  float src = -0.0f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[1], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[2], 0u);
  ck_assert_int_eq(s21_get_sign(dst), 1);
  ck_assert_int_eq(s21_get_scale(dst), 0);
}
END_TEST

// =========================================================================
// БЛОК 3: ТЕСТЫ НА ОТСЕЧЕНИЕ ЛИШНИХ НУЛЕЙ НА КОНЦЕ
// =========================================================================

START_TEST(test_trailing_zeros_1) {
  s21_decimal dst;
  float src = 0.1500f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq(dst.bits[0], 15);
  ck_assert_int_eq(s21_get_scale(dst), 2);
}
END_TEST

START_TEST(test_trailing_zeros_2) {
  s21_decimal dst;
  float src = 1.00000f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq(dst.bits[0], 1);
  ck_assert_int_eq(s21_get_scale(dst), 0);
}
END_TEST

// =========================================================================
// БЛОК 4: КАПРИЗНЫЕ ЧИСЛА И ОКРУГЛЕНИЯ
// =========================================================================

START_TEST(test_hard_rounding_1) {
  s21_decimal dst;
  float src = 11.23f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq(dst.bits[0], 1123);
  ck_assert_int_eq(s21_get_scale(dst), 2);
}
END_TEST

START_TEST(test_hard_rounding_2) {
  s21_decimal dst;
  float src = 0.0000123f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq(dst.bits[0], 123);
  ck_assert_int_eq(s21_get_scale(dst), 7);
}
END_TEST

START_TEST(test_precision_limit) {
  s21_decimal dst;
  float src = 1.23456789f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq(dst.bits[0], 1234568);
  ck_assert_int_eq(s21_get_scale(dst), 6);
}
END_TEST

START_TEST(test_half_rounding) {
  s21_decimal dst;
  float src =
      1.2345675f;  // float не гарантирует точное значение ровно посередине
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq(
      dst.bits[0],
      1234568);  // Ожидаемое форматирование этого float до 7 значащих цифр
  ck_assert_int_eq(s21_get_scale(dst), 6);
}
END_TEST

// =========================================================================
// БЛОК 5: СЛОЖНЫЕ ЭКСПОНЕНТЫ, ТОЧКИ И ЗНАКИ (ПРОВЕРКА ПАРСЕРА)
// =========================================================================

START_TEST(test_complex_1_23e27) {
  s21_decimal dst;
  float src = 1.23e27f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq(dst.bits[0], 2382364672U);
  ck_assert_uint_eq(dst.bits[1], 2610732475U);
  ck_assert_uint_eq(dst.bits[2], 66678433U);
  ck_assert_int_eq(s21_get_scale(dst), 0);
  ck_assert_int_eq(s21_get_sign(dst), 0);
}
END_TEST

START_TEST(test_complex_plus_small_exponent) {
  s21_decimal dst;
  float src = 1.23e1f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq(dst.bits[0], 123);
  ck_assert_int_eq(s21_get_scale(dst), 1);
}
END_TEST

START_TEST(test_complex_negative_exponent) {
  s21_decimal dst;
  float src = 1.234567e-20f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq(dst.bits[0], 1234567);
  ck_assert_int_eq(s21_get_scale(dst), 26);
  ck_assert_int_eq(s21_get_sign(dst), 0);
}
END_TEST

START_TEST(test_complex_negative_with_plus) {
  s21_decimal dst;
  float src = -7.654321e22f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(s21_get_sign(dst), 1);
  ck_assert_int_eq(s21_get_scale(dst), 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], 1332805632u);
  ck_assert_uint_eq((uint32_t)dst.bits[1], 1785540529u);
  ck_assert_uint_eq((uint32_t)dst.bits[2], 4149u);
}
END_TEST

// =========================================================================
// БЛОК 6: ЭКСТРЕМАЛЬНЫЕ ГРАНИЦЫ И АУДИТЫ РЕГИСТРОВ
// =========================================================================

START_TEST(test_extreme_1e27) {
  s21_decimal dst;
  float src = 1e27f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq(dst.bits[0], 3892314112U);
  ck_assert_uint_eq(dst.bits[1], 2681241660U);
  ck_assert_uint_eq(dst.bits[2], 54210108U);
  ck_assert_int_eq(s21_get_scale(dst), 0);
  ck_assert_int_eq(s21_get_sign(dst), 0);
}
END_TEST

START_TEST(test_audit_limit_1e28_minus) {
  s21_decimal dst;
  float src = 1e-28f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq(dst.bits[0], 1);
  ck_assert_int_eq(s21_get_scale(dst), 28);
}
END_TEST

START_TEST(test_audit_complex_1_234567e25) {
  s21_decimal dst;
  float src = 1.234567e25f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq(dst.bits[0], 2841116672U);
  ck_assert_uint_eq(dst.bits[1], 479917308U);
  ck_assert_uint_eq(dst.bits[2], 669260U);
  ck_assert_int_eq(s21_get_scale(dst), 0);
  ck_assert_int_eq(s21_get_sign(dst), 0);
}
END_TEST

/*
 * Максимум decimal (2^96 - 1) не представим типом float.
 * Этот литерал округляется до 2^96, то есть уже превышает допустимый диапазон.
 */
START_TEST(test_decimal_max_float_literal_overflows_positive) {
  s21_decimal dst = {{999u, 999u, 999u, 999u}};
  float src = 79228162514264337593543950335.0f;

  int error = s21_from_float_to_decimal(src, &dst);

  ck_assert_int_eq(error, 1);
  assert_decimal_is_zero(dst);
}
END_TEST

START_TEST(test_overflow_large_positive) {
  s21_decimal dst;
  dst.bits[0] = dst.bits[1] = dst.bits[2] = dst.bits[3] = 999;
  float src = 79228162514264337593543950335.0f * 10.0f;
  int error = s21_from_float_to_decimal(src, &dst);

  ck_assert_int_eq(error, 1);
  ck_assert_uint_eq(dst.bits[0], 0);
  ck_assert_uint_eq(dst.bits[1], 0);
  ck_assert_uint_eq(dst.bits[2], 0);
  ck_assert_uint_eq(dst.bits[3], 0);
  assert_decimal_is_zero(dst);
}
END_TEST

/* Та же граничная ситуация для отрицательного значения. */
START_TEST(test_decimal_max_float_literal_overflows_negative) {
  s21_decimal dst = {{999u, 999u, 999u, 999u}};
  float src = -79228162514264337593543950335.0f;

  int error = s21_from_float_to_decimal(src, &dst);

  ck_assert_int_eq(error, 1);
  assert_decimal_is_zero(dst);
}
END_TEST

START_TEST(test_overflow_large_negative) {
  s21_decimal dst;
  dst.bits[0] = dst.bits[1] = dst.bits[2] = dst.bits[3] = 999;
  float src = -79228162514264337593543950335.0f * 10.0f;
  int error = s21_from_float_to_decimal(src, &dst);

  ck_assert_int_eq(error, 1);
  ck_assert_uint_eq(dst.bits[0], 0);
  ck_assert_uint_eq(dst.bits[1], 0);
  ck_assert_uint_eq(dst.bits[2], 0);
  ck_assert_uint_eq(dst.bits[3], 0);
  assert_decimal_is_zero(dst);
}
END_TEST

// =========================================================================
// БЛОК 7: ОКРУГЛЕНИЕ ПРИ ТОЧНОСТИ 7 ЗНАЧАЩИХ ЦИФР (НЕ ТОЧНЫЕ HALF-WAY ТЕСТЫ)
// =========================================================================

START_TEST(test_rounding_precision_lower) {
  s21_decimal dst;
  float src = 1.2345665f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq(dst.bits[0], 1234566);
  ck_assert_int_eq(s21_get_scale(dst), 6);
}
END_TEST

START_TEST(test_rounding_precision_upper) {
  s21_decimal dst;
  float src = 1.2345675f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq(dst.bits[0], 1234568);
  ck_assert_int_eq(s21_get_scale(dst), 6);
}
END_TEST

// =========================================================================
// БЛОК 8: КРАЕВЫЕ СЛУЧАИ И ОШИБКИ КОНВЕРТАЦИИ
// =========================================================================

START_TEST(test_error_nan) {
  s21_decimal dst;
  float src = NAN;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 1);
  assert_decimal_is_zero(dst);
}
END_TEST

START_TEST(test_error_inf_positive) {
  s21_decimal dst;
  float src = INFINITY;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 1);
  assert_decimal_is_zero(dst);
}
END_TEST

START_TEST(test_error_inf_negative) {
  s21_decimal dst;
  float src = -INFINITY;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 1);
  assert_decimal_is_zero(dst);
}
END_TEST

START_TEST(test_error_too_small_positive) {
  s21_decimal dst;
  dst.bits[0] = dst.bits[1] = dst.bits[2] = dst.bits[3] = 999;
  float src = 1e-35f;
  int error = s21_from_float_to_decimal(src, &dst);

  ck_assert_int_eq(error, 1);
  ck_assert_uint_eq(dst.bits[0], 0);
  ck_assert_uint_eq(dst.bits[1], 0);
  ck_assert_uint_eq(dst.bits[2], 0);
  ck_assert_uint_eq(dst.bits[3], 0);
  assert_decimal_is_zero(dst);
}
END_TEST

START_TEST(test_error_too_small_negative) {
  s21_decimal dst;
  dst.bits[0] = dst.bits[1] = dst.bits[2] = dst.bits[3] = 999;
  float src = -1e-35f;
  int error = s21_from_float_to_decimal(src, &dst);

  ck_assert_int_eq(error, 1);
  ck_assert_uint_eq(dst.bits[0], 0);
  ck_assert_uint_eq(dst.bits[1], 0);
  ck_assert_uint_eq(dst.bits[2], 0);
  ck_assert_uint_eq(dst.bits[3], 0);
  assert_decimal_is_zero(dst);
}
END_TEST

START_TEST(test_error_too_big_positive) {
  s21_decimal dst = {{999u, 999u, 999u, 999u}};
  float src = 1e32f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 1);
  assert_decimal_is_zero(dst);
}
END_TEST

START_TEST(test_error_too_big_negative) {
  s21_decimal dst;
  dst.bits[0] = dst.bits[1] = dst.bits[2] = dst.bits[3] = 999;
  float src = -1e32f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 1);
  assert_decimal_is_zero(dst);
}
END_TEST

START_TEST(test_error_null_pointer) {
  float src = 123.45f;
  int error = s21_from_float_to_decimal(src, NULL);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_killer_number) {
  s21_decimal dst;
  float src = 0.00001234567f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], 1234567u);
  ck_assert_uint_eq((uint32_t)dst.bits[1], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[2], 0u);
  ck_assert_int_eq(s21_get_scale(dst), 11);
  ck_assert_int_eq(s21_get_sign(dst), 0);
}
END_TEST

// 1.1e-28 is >= the smallest supported decimal step. It must not
// produce a decimal with scale 29; with scale limited to 28, it rounds to
// 1e-28.
START_TEST(test_scale_must_not_exceed_28) {
  s21_decimal dst;
  float src = 1.1e-28f;
  int error = s21_from_float_to_decimal(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_le(s21_get_scale(dst), 28);
  ck_assert_uint_eq((uint32_t)dst.bits[0], 1u);
  ck_assert_uint_eq((uint32_t)dst.bits[1], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[2], 0u);
  ck_assert_int_eq(s21_get_sign(dst), 0);
}
END_TEST

START_TEST(test_tiny_value_below_minimum) {
  s21_decimal dst;
  dst.bits[0] = dst.bits[1] = dst.bits[2] = dst.bits[3] = 999;
  float src = 0.9999999e-28f;
  int error = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(error, 1);
  assert_decimal_is_zero(dst);
}
END_TEST

// =========================================================================
// ДОПОЛНИТЕЛЬНЫЕ ТЕСТЫ ДЛЯ МАСШТАБА И ОКРУГЛЕНИЯ
// =========================================================================

START_TEST(test_scale_over_28_multiple_digits) {
  s21_decimal dst;
  int error = s21_from_float_to_decimal(1.234567e-28f, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], 1u);
  ck_assert_uint_eq((uint32_t)dst.bits[1], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[2], 0u);
  ck_assert_int_eq(s21_get_scale(dst), 28);
}
END_TEST

START_TEST(test_scale_rounding_up) {
  s21_decimal dst;
  int error = s21_from_float_to_decimal(1.9e-28f, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], 2u);
  ck_assert_int_eq(s21_get_scale(dst), 28);
}
END_TEST

START_TEST(test_scale_bankers_round_odd) {
  s21_decimal dst;
  int error = s21_from_float_to_decimal(1.5e-28f, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], 2u);
  ck_assert_int_eq(s21_get_scale(dst), 28);
}
END_TEST

START_TEST(test_scale_bankers_round_even) {
  s21_decimal dst;
  int error = s21_from_float_to_decimal(2.5e-28f, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], 2u);
  ck_assert_int_eq(s21_get_scale(dst), 28);
}
END_TEST

START_TEST(test_scale_multiple_digits_round_up) {
  s21_decimal dst;
  int error = s21_from_float_to_decimal(2.500001e-28f, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], 3u);
  ck_assert_uint_eq((uint32_t)dst.bits[1], 0u);
  ck_assert_uint_eq((uint32_t)dst.bits[2], 0u);
  ck_assert_int_eq(s21_get_scale(dst), 28);
}
END_TEST

START_TEST(test_scale_multiple_digits_round_down) {
  s21_decimal dst;
  int error = s21_from_float_to_decimal(2.499999e-28f, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], 2u);
  ck_assert_int_eq(s21_get_scale(dst), 28);
}
END_TEST

START_TEST(test_scale_round_negative) {
  s21_decimal dst;
  int error = s21_from_float_to_decimal(-1.9e-28f, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], 2u);
  ck_assert_int_eq(s21_get_scale(dst), 28);
  ck_assert_int_eq(s21_get_sign(dst), 1);
}
END_TEST

START_TEST(s21_float_to_decimal_minimum_neighbors) {
  float sign = _i ? -1.0f : 1.0f;
  s21_decimal dst = {{1u, 2u, 3u, 4u}};
  float below = nextafterf(1e-28f, 0.0f);
  ck_assert_int_eq(s21_from_float_to_decimal(sign * below, &dst), 1);
  assert_decimal_is_zero(dst);

  float above = nextafterf(1e-28f, INFINITY);
  ck_assert_int_eq(s21_from_float_to_decimal(sign * above, &dst), 0);
  ck_assert_uint_eq(dst.bits[0], 1u);
  ck_assert_uint_eq(dst.bits[1], 0u);
  ck_assert_uint_eq(dst.bits[2], 0u);
  ck_assert_uint_eq(dst.bits[3], s21_decimal_flags(28, _i));
}
END_TEST

/* Ближайший представимый float ниже 2^96 ещё входит в диапазон decimal. */
START_TEST(test_float_below_2pow96_is_accepted) {
  s21_decimal dst;
  float src = nextafterf(0x1p96f, 0.0f);

  int error = s21_from_float_to_decimal(src, &dst);

  ck_assert_int_eq(error, 0);
  // Округлённое значение равно 7 922 816 × 10^22.
  ck_assert_uint_eq(dst.bits[0], 0x20000000u);
  ck_assert_uint_eq(dst.bits[1], 0xb392b21au);
  ck_assert_uint_eq(dst.bits[2], 0xffffff77u);
  ck_assert_int_eq(s21_get_scale(dst), 0);
}
END_TEST

/* 12 500 005 — точная половина при точности в семь значащих цифр; выбираем
 * чётный результат. */
START_TEST(test_bankers_round_tie_to_even_lower) {
  s21_decimal dst;
  int error = s21_from_float_to_decimal(12500005.0f, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], 12500000u);
  ck_assert_int_eq(s21_get_scale(dst), 0);
}
END_TEST

/* 12 500 015 — точная половина; нечётный нижний вариант округляется к чётному
 * верхнему. */
START_TEST(test_bankers_round_tie_to_even_upper) {
  s21_decimal dst;
  int error = s21_from_float_to_decimal(12500015.0f, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((uint32_t)dst.bits[0], 12500020u);
  ck_assert_int_eq(s21_get_scale(dst), 0);
}
END_TEST

// =========================================================================
// ФУНКЦИЯ ИНИЦИАЛИЗАЦИИ И СБОРКИ ВСЕХ ТЕСТОВ В НАБОР (SUITE)
// =========================================================================

static void add_basic_float_tests(TCase* tc) {
  // Блок 1: Базовые значения.
  tcase_add_test(tc, test_normal_positive);
  tcase_add_test(tc, test_normal_negative);
  tcase_add_test(tc, test_pure_int);
  tcase_add_test(tc, test_pure_int_negative);
  tcase_add_test(tc, test_10000);
  tcase_add_test(tc, test_large_float);

  // Блок 2: Нули.
  tcase_add_test(tc, test_zero);
  tcase_add_test(tc, test_minus_zero);

  // Блок 3: Дроби и конечные нули.
  tcase_add_test(tc, test_trailing_zeros_1);
  tcase_add_test(tc, test_trailing_zeros_2);

  // Блок 4: Точность и округление.
  tcase_add_test(tc, test_hard_rounding_1);
  tcase_add_test(tc, test_hard_rounding_2);
  tcase_add_test(tc, test_precision_limit);
  tcase_add_test(tc, test_half_rounding);
  tcase_add_test(tc, test_rounding_precision_lower);
  tcase_add_test(tc, test_rounding_precision_upper);
  tcase_add_test(tc, test_bankers_round_tie_to_even_lower);
  tcase_add_test(tc, test_bankers_round_tie_to_even_upper);
}

static void add_extended_float_tests(TCase* tc) {
  // Блок 5: Экспоненты и большие мантиссы.
  tcase_add_test(tc, test_complex_1_23e27);
  tcase_add_test(tc, test_complex_plus_small_exponent);
  tcase_add_test(tc, test_complex_negative_exponent);
  tcase_add_test(tc, test_complex_negative_with_plus);
  tcase_add_test(tc, test_extreme_1e27);
  tcase_add_test(tc, test_audit_complex_1_234567e25);
  tcase_add_test(tc, test_killer_number);

  // Блок 6: Масштаб и минимальные значения.
  tcase_add_test(tc, test_audit_limit_1e28_minus);
  tcase_add_test(tc, test_scale_must_not_exceed_28);
  tcase_add_test(tc, test_tiny_value_below_minimum);
  tcase_add_loop_test(tc, s21_float_to_decimal_minimum_neighbors, 0, 2);
  tcase_add_test(tc, test_scale_over_28_multiple_digits);
  tcase_add_test(tc, test_scale_rounding_up);
  tcase_add_test(tc, test_scale_bankers_round_odd);
  tcase_add_test(tc, test_scale_bankers_round_even);
  tcase_add_test(tc, test_scale_multiple_digits_round_up);
  tcase_add_test(tc, test_scale_multiple_digits_round_down);
  tcase_add_test(tc, test_scale_round_negative);

  // Блок 7: Максимальная граница и переполнение.
  tcase_add_test(tc, test_decimal_max_float_literal_overflows_positive);
  tcase_add_test(tc, test_decimal_max_float_literal_overflows_negative);
  tcase_add_test(tc, test_float_below_2pow96_is_accepted);
  tcase_add_test(tc, test_overflow_large_positive);
  tcase_add_test(tc, test_overflow_large_negative);

  // Блок 8: Ошибки конвертации.
  tcase_add_test(tc, test_error_nan);
  tcase_add_test(tc, test_error_inf_positive);
  tcase_add_test(tc, test_error_inf_negative);
  tcase_add_test(tc, test_error_too_small_positive);
  tcase_add_test(tc, test_error_too_small_negative);
  tcase_add_test(tc, test_error_too_big_positive);
  tcase_add_test(tc, test_error_too_big_negative);
  tcase_add_test(tc, test_error_null_pointer);
}

Suite* s21_float_to_decimal_suite(void) {
  Suite* s = suite_create("s21_from_float_suite");
  TCase* tc_core = tcase_create("Core_Tests");

  add_basic_float_tests(tc_core);
  add_extended_float_tests(tc_core);

  suite_add_tcase(s, tc_core);
  return s;
}
