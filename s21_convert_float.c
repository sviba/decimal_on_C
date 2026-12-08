#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "s21_decimal_internal.h"

static void s21_multiply_decimal_by_10(s21_decimal* d) {
  uint64_t overflow = 0;

  for (int i = 0; i < 3; i++) {
    uint64_t cur = (uint64_t)d->bits[i] * 10 + overflow;
    d->bits[i] = (uint32_t)(cur & 0xFFFFFFFF);
    overflow = cur >> 32;
  }
}

static int s21_get_float_scale(float src, s21_decimal* dst) {
  char str[32];
  snprintf(str, sizeof(str), "%.7g", src);

  int scale = 0;
  char* e_ptr = strchr(str, 'e');
  if (!e_ptr) e_ptr = strchr(str, 'E');

  if (e_ptr) {
    int exp_val = atoi(e_ptr + 1);
    *e_ptr = '\0';

    char* dot = strchr(str, '.');
    if (dot) {
      scale = (int)strlen(dot + 1) - exp_val;
      memmove(dot, dot + 1, strlen(dot + 1) + 1);
    } else {
      scale = -exp_val;
    }
  } else {
    char* dot = strchr(str, '.');
    if (dot) {
      scale = (int)strlen(dot + 1);
      memmove(dot, dot + 1, strlen(dot + 1) + 1);
    }
  }

  dst->bits[0] = (uint32_t)strtoul(str, NULL, 10);  // Мантиса

  return scale;
}

int s21_from_float_to_decimal(float src, s21_decimal* dst) {
  int error = 0;
  if (!dst) error = 1;
  if (!error) {
    dst->bits[0] = dst->bits[1] = dst->bits[2] = dst->bits[3] = 0;
    if (isnan(src) || isinf(src)) error = 1;
    if (src != 0.0f && fabsf(src) < 1e-28f) error = 1;
    if (fabsf(src) >= 0x1p96f) error = 1;
  }
  if (error) return error;

  uint32_t sign = signbit(src) ? 1 : 0;
  if (sign) src = -src;

  int scale = s21_get_float_scale(src, dst);

  if (scale > 28) {
    float remainder = dst->bits[0];
    while (scale > 28) {
      dst->bits[0] = dst->bits[0] / 10;
      remainder = remainder / 10;
      scale--;
    }
    remainder -= dst->bits[0];

    if (remainder > 0.5) dst->bits[0] += 1;
    if (remainder == 0.5 && (dst->bits[0] % 2) != 0) {
      dst->bits[0] += 1;
    }
  }

  while (scale < 0) {
    s21_multiply_decimal_by_10(dst);
    scale++;
  }

  dst->bits[3] = s21_decimal_flags(scale, sign);
  return 0;
}

int s21_from_decimal_to_float(s21_decimal src, float* dst) {
  int error = 0;
  int scale = 0;
  if (!dst) error = 1;
  if (!error) {
    if ((src.bits[3] & 0x7F00FFFF) != 0) error = 1;
    scale = s21_get_scale(src);
    if (scale > 28) error = 1;
  }
  if (error) return error;

  uint32_t temp[3] = {src.bits[0], src.bits[1], src.bits[2]};
  char str[32] = {0};
  int len = 0;

  do {
    uint64_t remainder = 0;
    for (int i = 2; i >= 0; i--) {
      uint64_t cur = (remainder << 32) | temp[i];
      temp[i] = (uint32_t)(cur / 10);
      remainder = cur % 10;
    }
    str[len++] = (char)('0' + remainder);
  } while (temp[0] || temp[1] || temp[2]);

  for (int i = 0; i < len / 2; i++) {
    char tmp = str[i];
    str[i] = str[len - 1 - i];
    str[len - 1 - i] = tmp;
  }

  char text[64];
  snprintf(text, sizeof(text), "%s%se-%d", s21_get_sign(src) ? "-" : "", str,
           scale);

  *dst = strtof(text, NULL);

  return 0;
}
