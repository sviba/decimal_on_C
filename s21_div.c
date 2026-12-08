#include "s21_decimal_internal.h"

// Деление целых мантисс столбиком в двоичной системе.
static s21_big_decimal s21_divide_mantissas(s21_big_decimal numerator,
                                            s21_big_decimal denominator,
                                            s21_big_decimal* remainder) {
  s21_big_decimal quotient = {0};
  for (int bit = 95; bit >= 0; bit--) {
    uint32_t carry = (numerator.bits[bit / 32] >> (bit % 32)) & 1u;
    for (int word = 0; word < 4; word++) {
      uint32_t next = remainder->bits[word] >> 31;
      remainder->bits[word] = (remainder->bits[word] << 1) | carry;
      carry = next;
    }
    if (s21_big_compare_mantissas(*remainder, denominator) >= 0) {
      *remainder = s21_big_sub_mantissas(*remainder, denominator);
      quotient.bits[bit / 32] |= 1u << (bit % 32);
    }
  }
  return quotient;
}

// До умножения остаток меньше знаменателя, поэтому цифра не превышает 9.
static uint32_t s21_next_quotient_digit(s21_big_decimal* remainder,
                                        s21_big_decimal denominator) {
  uint32_t digit = 0;
  s21_big_multiply_by_10(remainder);
  while (s21_big_compare_mantissas(*remainder, denominator) >= 0) {
    *remainder = s21_big_sub_mantissas(*remainder, denominator);
    digit++;
  }
  return digit;
}

static void s21_append_digit(s21_big_decimal* quotient, uint32_t digit) {
  s21_big_decimal addend = {.bits = {digit}};
  s21_big_multiply_by_10(quotient);
  *quotient = s21_big_add_mantissas(*quotient, addend);
}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  if (!result) return S21_ARITHMETIC_NULL_RESULT;
  *result = (s21_decimal){0};

  s21_big_decimal numerator = s21_to_big(value_1);
  s21_big_decimal denominator = s21_to_big(value_2);
  const s21_big_decimal zero = {0};
  const s21_big_decimal max_mantissa = {
      .bits = {UINT32_MAX, UINT32_MAX, UINT32_MAX}};
  if (!s21_big_compare_mantissas(denominator, zero)) return 3;

  s21_big_decimal remainder = {0};
  s21_big_decimal quotient =
      s21_divide_mantissas(numerator, denominator, &remainder);

  int scale = (int)numerator.scale - (int)denominator.scale;
  while (scale < 0 || (scale < 29 &&
                       s21_big_compare_mantissas(quotient, max_mantissa) <= 0 &&
                       s21_big_compare_mantissas(remainder, zero))) {
    s21_append_digit(&quotient,
                     s21_next_quotient_digit(&remainder, denominator));
    scale++;
  }

  // Первая лишняя цифра уже в частном. Ненулевой остаток отличает
  // точную половину от числа чуть больше половины при банковском округлении.
  if (scale > 0 && s21_big_compare_mantissas(remainder, zero)) {
    s21_append_digit(&quotient, 1);
    scale++;
  }

  quotient.scale = scale;
  quotient.sign = numerator.sign ^ denominator.sign;
  int error = 0;
  *result = s21_to_standard(quotient, &error);
  return error;
}
