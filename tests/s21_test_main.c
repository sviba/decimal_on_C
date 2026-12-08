#include "s21_tests.h"

int main(void) {
  int number_failed = 0;
  SRunner* sr = NULL;

  // Преобразователи
  sr = srunner_create(s21_float_to_decimal_suite());
  srunner_add_suite(sr, s21_decimal_to_float_suite());
  srunner_add_suite(sr, s21_from_int_to_decimal_suite());
  srunner_add_suite(sr, s21_from_decimal_to_int_suite());

  // Арифметические операторы
  srunner_add_suite(sr, s21_add_suite());
  srunner_add_suite(sr, s21_sub_suite());
  srunner_add_suite(sr, s21_mul_div_suite());
  srunner_add_suite(sr, s21_compare_suite());
  srunner_add_suite(sr, s21_other_suite());

  // Запуск всех тестов
  srunner_run_all(sr, CK_NORMAL);

  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
