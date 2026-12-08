#include <limits.h>

#include "s21_decimal_internal.h"

int s21_from_int_to_decimal(int src, s21_decimal* dst) {
  if (!dst) return 1;

  dst->bits[0] = dst->bits[1] = dst->bits[2] = dst->bits[3] = 0;

  uint32_t sign = 0;
  uint32_t mantisa = 0;
  if (src < 0) {
    sign = 1;
    mantisa = -(uint32_t)src;
  } else
    mantisa = src;

  dst->bits[0] = mantisa;
  dst->bits[3] = (sign << 31);
  return 0;
}

int s21_from_decimal_to_int(s21_decimal src, int* dst) {
  int error = 0;
  int scale = 0;

  if (!dst) error = 1;
  if (!error) {
    if ((src.bits[3] & 0x7F00FFFF) != 0) error = 1;
    scale = s21_get_scale(src);
    if (scale > 28) error = 1;
  }
  if (error) return error;

  uint32_t sign = s21_get_sign(src);
  uint32_t temp[3] = {src.bits[0], src.bits[1], src.bits[2]};

  while (scale) {
    uint64_t remainder = 0;

    for (int i = 2; i >= 0; i--) {
      uint64_t cur = (remainder << 32) | temp[i];

      temp[i] = (uint32_t)(cur / 10);

      remainder = cur % 10;
    }
    scale--;
  }

  if (temp[1] != 0 || temp[2] != 0) error = 1;

  long long mantisa = temp[0];

  if (sign) mantisa = -mantisa;

  if (mantisa > INT_MAX) error = 1;
  if (mantisa < INT_MIN) error = 1;

  if (!error) *dst = (int)mantisa;

  return error;
}
