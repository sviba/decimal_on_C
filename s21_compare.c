#include "s21_decimal_internal.h"

static int s21_signum(s21_decimal value) {
  int sign = 0;
  if (value.bits[0] || value.bits[1] || value.bits[2]) {
    sign = s21_get_sign(value) ? -1 : 1;
  }
  return sign;
}

static int s21_compare(s21_decimal a, s21_decimal b) {
  int sign_a = s21_signum(a);
  int sign_b = s21_signum(b);
  int order = 0;
  if (sign_a != sign_b) {
    order = sign_a < sign_b ? -1 : 1;
  } else if (sign_a != 0) {
    s21_big_decimal left, right;
    s21_prepare_big_operands(a, b, &left, &right);
    order = sign_a * s21_big_compare_mantissas(left, right);
  }
  return order;
}

int s21_is_less(s21_decimal a, s21_decimal b) { return s21_compare(a, b) < 0; }

int s21_is_less_or_equal(s21_decimal a, s21_decimal b) {
  return s21_compare(a, b) <= 0;
}

int s21_is_greater(s21_decimal a, s21_decimal b) {
  return s21_compare(a, b) > 0;
}

int s21_is_greater_or_equal(s21_decimal a, s21_decimal b) {
  return s21_compare(a, b) >= 0;
}

int s21_is_equal(s21_decimal a, s21_decimal b) {
  return s21_compare(a, b) == 0;
}

int s21_is_not_equal(s21_decimal a, s21_decimal b) {
  return s21_compare(a, b) != 0;
}
