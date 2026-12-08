#include "s21_decimal_internal.h"

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  if (!result) return S21_ARITHMETIC_NULL_RESULT;
  int error = 0;
  s21_big_decimal v1 = {0};
  s21_big_decimal v2 = {0};

  s21_prepare_big_operands(value_1, value_2, &v1, &v2);

  s21_big_decimal res = {0};

  if (v1.sign == v2.sign) {
    res = s21_big_add_mantissas(v1, v2);
    *result = s21_to_standard(res, &error);
  } else if (!v1.sign) {
    value_2.bits[3] &= ~(1u << 31);
    error = s21_sub(value_1, value_2, result);
  } else {
    value_1.bits[3] &= ~(1u << 31);
    error = s21_sub(value_2, value_1, result);
  }

  return error;
}

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  if (!result) return S21_ARITHMETIC_NULL_RESULT;
  int error = 0;

  s21_big_decimal v1 = {0};
  s21_big_decimal v2 = {0};

  s21_prepare_big_operands(value_1, value_2, &v1, &v2);

  s21_big_decimal res = {0};

  if (v1.sign == v2.sign) {
    int order = s21_big_compare_mantissas(v1, v2);

    if (order > 0) {
      res = s21_big_sub_mantissas(v1, v2);
      res.sign = v1.sign;
    }

    if (order < 0) {
      res = s21_big_sub_mantissas(v2, v1);
      res.sign = !v1.sign;
    }

    res.scale = v1.scale;
    *result = s21_to_standard(res, &error);
  } else if (v1.sign) {
    v2.sign = 1;
    res = s21_big_add_mantissas(v1, v2);
    *result = s21_to_standard(res, &error);
  } else {
    v2.sign = 0;
    res = s21_big_add_mantissas(v1, v2);
    *result = s21_to_standard(res, &error);
  }

  return error;
}
