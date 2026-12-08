#include "s21_decimal_internal.h"

static void s21_big_mul_mantissas(s21_big_decimal v1, s21_big_decimal v2,
                                  s21_big_decimal* res) {
  for (int i = 0; i < 3; i++) {
    uint64_t carry = 0;
    for (int j = 0; j < 3; j++) {
      uint64_t cur =
          (uint64_t)v1.bits[i] * v2.bits[j] + res->bits[i + j] + carry;
      res->bits[i + j] = (uint32_t)(cur & 0xFFFFFFFFu);
      carry = cur >> 32;
    }

    int k = i + 3;
    while (carry > 0 && k < 6) {
      uint64_t cur = (uint64_t)res->bits[k] + carry;
      res->bits[k] = (uint32_t)(cur & 0xFFFFFFFFu);
      carry = cur >> 32;
      k++;
    }
  }
}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  if (!result) return S21_ARITHMETIC_NULL_RESULT;

  s21_big_decimal v1 = s21_to_big(value_1);
  s21_big_decimal v2 = s21_to_big(value_2);
  s21_big_decimal res = {0};

  res.sign = v1.sign ^ v2.sign;
  res.scale = v1.scale + v2.scale;

  s21_big_mul_mantissas(v1, v2, &res);

  int error = 0;
  *result = s21_to_standard(res, &error);
  return error;
}
