#ifndef S21_DECIMAL_INTERNAL_H
#define S21_DECIMAL_INTERNAL_H

#include "s21_decimal.h"

typedef struct {
  uint32_t bits[6];
  uint32_t scale;
  uint32_t sign;
} s21_big_decimal;

// Хелперы
int s21_get_sign(s21_decimal a);
int s21_get_scale(s21_decimal a);
uint32_t s21_decimal_flags(uint32_t scale, uint32_t sign);
s21_big_decimal s21_to_big(s21_decimal d);
void s21_prepare_big_operands(s21_decimal value_1, s21_decimal value_2,
                              s21_big_decimal* v1, s21_big_decimal* v2);
int s21_big_compare_mantissas(s21_big_decimal a, s21_big_decimal b);
void s21_big_multiply_by_10(s21_big_decimal* big);
uint32_t s21_big_divide_by_10(s21_big_decimal* big);
s21_big_decimal s21_big_add_mantissas(s21_big_decimal a, s21_big_decimal b);
s21_big_decimal s21_big_sub_mantissas(s21_big_decimal a, s21_big_decimal b);
s21_decimal s21_to_standard(s21_big_decimal big, int* error);

#endif
