#include "s21_decimal_internal.h"

typedef enum { S21_TRUNCATE, S21_FLOOR, S21_ROUND } s21_rounding_mode;

static int s21_is_valid(s21_decimal value) {
  return (value.bits[3] & 0x7F00FFFFu) == 0 && s21_get_scale(value) <= 28;
}

static int s21_round_to_integer(s21_decimal value, s21_decimal* result,
                                s21_rounding_mode mode) {
  if (!result || !s21_is_valid(value)) return 1;

  s21_big_decimal integer = s21_to_big(value);
  uint32_t tenths = 0;
  int has_fraction = 0;
  while (integer.scale > 0) {
    tenths = s21_big_divide_by_10(&integer);
    if (tenths != 0) has_fraction = 1;
    integer.scale--;
  }

  if ((mode == S21_FLOOR && integer.sign && has_fraction) ||
      (mode == S21_ROUND && tenths >= 5)) {
    const s21_big_decimal one = {.bits = {1}};
    integer = s21_big_add_mantissas(integer, one);
  }
  int error = 0;
  *result = s21_to_standard(integer, &error);
  return error;
}

int s21_floor(s21_decimal value, s21_decimal* result) {
  return s21_round_to_integer(value, result, S21_FLOOR);
}

int s21_round(s21_decimal value, s21_decimal* result) {
  return s21_round_to_integer(value, result, S21_ROUND);
}

int s21_truncate(s21_decimal value, s21_decimal* result) {
  return s21_round_to_integer(value, result, S21_TRUNCATE);
}

int s21_negate(s21_decimal value, s21_decimal* result) {
  if (!result || !s21_is_valid(value)) return 1;
  value.bits[3] ^= 1u << 31;
  *result = value;
  return 0;
}
