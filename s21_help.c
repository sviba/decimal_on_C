#include "s21_decimal_internal.h"

// Получает знак числа: 0 — положительное, 1 — отрицательное.
int s21_get_sign(s21_decimal d) { return (d.bits[3] >> 31) & 1; }

// Узнаем степень
int s21_get_scale(s21_decimal d) { return (d.bits[3] >> 16) & 255; }

// Формирует степень и знак
uint32_t s21_decimal_flags(uint32_t scale, uint32_t sign) {
  return (sign << 31) | (scale << 16);
}

// Преобразует обычный decimal в расширенный big_decimal.
s21_big_decimal s21_to_big(s21_decimal d) {
  s21_big_decimal big = {0};
  big.bits[0] = d.bits[0];
  big.bits[1] = d.bits[1];
  big.bits[2] = d.bits[2];
  big.scale = s21_get_scale(d);
  big.sign = s21_get_sign(d);
  return big;
}

// Умножает расширенную мантиссу на 10.
void s21_big_multiply_by_10(s21_big_decimal* big) {
  uint64_t carry = 0;
  for (int i = 0; i < 6; i++) {
    uint64_t cur = (uint64_t)big->bits[i] * 10 + carry;
    big->bits[i] = (uint32_t)(cur & 0xFFFFFFFF);
    carry = cur >> 32;
  }
}

// Делит расширенную мантиссу на 10 и возвращает остаток.
uint32_t s21_big_divide_by_10(s21_big_decimal* big) {
  uint64_t remainder = 0;

  for (int i = 5; i >= 0; i--) {
    uint64_t cur = (remainder << 32) | big->bits[i];
    big->bits[i] = (uint32_t)(cur / 10);
    remainder = cur % 10;
  }

  return (uint32_t)remainder;
}

// Приводит мантиссы к одному масштабу без потери точности.
void s21_prepare_big_operands(s21_decimal value_1, s21_decimal value_2,
                              s21_big_decimal* v1, s21_big_decimal* v2) {
  *v1 = s21_to_big(value_1);
  *v2 = s21_to_big(value_2);

  while (v1->scale < v2->scale) {
    s21_big_multiply_by_10(v1);
    v1->scale++;
  }

  while (v2->scale < v1->scale) {
    s21_big_multiply_by_10(v2);
    v2->scale++;
  }
}

// Сравнивает модули после приведения к одному масштабу.
int s21_big_compare_mantissas(s21_big_decimal a, s21_big_decimal b) {
  int order = 0;
  for (int i = 5; i >= 0 && !order; i--) {
    order = (a.bits[i] > b.bits[i]) - (a.bits[i] < b.bits[i]);
  }
  return order;
}

// Складывает мантиссы двух расширенных чисел.
s21_big_decimal s21_big_add_mantissas(s21_big_decimal a, s21_big_decimal b) {
  s21_big_decimal res = {0};
  uint64_t carry = 0;
  for (int i = 0; i < 6; i++) {
    uint64_t cur = (uint64_t)a.bits[i] + (uint64_t)b.bits[i] + carry;
    res.bits[i] = (uint32_t)(cur & 0xFFFFFFFF);
    carry = cur >> 32;
  }
  res.scale = a.scale;
  res.sign = a.sign;
  return res;
}

// Вычитает мантиссу b из a. Предполагается, что a >= b.
s21_big_decimal s21_big_sub_mantissas(s21_big_decimal a, s21_big_decimal b) {
  s21_big_decimal res = {0};
  uint64_t borrow = 0;

  for (int i = 0; i < 6; i++) {
    uint64_t sub = (uint64_t)b.bits[i] + borrow;

    if (a.bits[i] < sub) {
      res.bits[i] = (uint32_t)((1ULL << 32) + a.bits[i] - sub);
      borrow = 1;
    } else {
      res.bits[i] = (uint32_t)(a.bits[i] - sub);
      borrow = 0;
    }
  }
  res.sign = a.sign;

  return res;
}

// Преобразует big_decimal в обычный decimal с уменьшением масштаба и
// округлением. Устанавливает код ошибки при переполнении.
s21_decimal s21_to_standard(s21_big_decimal big, int* error) {
  s21_decimal res = {{0, 0, 0, 0}};
  uint32_t remainder = 0;
  int sticky_bit = 0;

  while ((big.bits[3] || big.bits[4] || big.bits[5] || big.scale > 28) &&
         big.scale > 0) {
    if (remainder > 0) sticky_bit = 1;

    remainder = s21_big_divide_by_10(&big);
    big.scale--;
  }

  int is_even = ((big.bits[0] & 1) == 0);
  int is_max = (big.bits[0] & big.bits[1] & big.bits[2]) == UINT32_MAX;

  if (remainder > 5 || (remainder == 5 && sticky_bit) ||
      (remainder == 5 && !sticky_bit && !is_even)) {
    if (is_max && big.scale > 0) {
      (void)s21_big_divide_by_10(&big);
      big.scale--;
    }

    uint64_t carry = 1;
    for (int i = 0; i < 6 && carry; i++) {
      uint64_t cur = (uint64_t)big.bits[i] + carry;
      big.bits[i] = (uint32_t)(cur & 0xFFFFFFFF);
      carry = cur >> 32;
    }
  }

  if (big.bits[3] || big.bits[4] || big.bits[5]) {
    *error = big.sign ? 2 : 1;
  } else {
    res.bits[0] = big.bits[0];
    res.bits[1] = big.bits[1];
    res.bits[2] = big.bits[2];
    res.bits[3] = s21_decimal_flags(big.scale, big.sign);
  }

  return res;
}
