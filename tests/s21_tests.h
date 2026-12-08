#ifndef S21_TESTS_H
#define S21_TESTS_H

#include <check.h>
#include <limits.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#include "../s21_decimal_internal.h"

// Преобразователи
Suite* s21_float_to_decimal_suite(void);
Suite* s21_decimal_to_float_suite(void);
Suite* s21_from_int_to_decimal_suite(void);
Suite* s21_from_decimal_to_int_suite(void);

// Арифметические операторы
Suite* s21_add_suite(void);
Suite* s21_sub_suite(void);
Suite* s21_mul_div_suite(void);
Suite* s21_compare_suite(void);
Suite* s21_other_suite(void);

#endif
