#include "../s21_decimal.h"

int s21_is_equal(s21_decimal value_1, s21_decimal value_2) {
  s21_long_decimal long_value_1 = ZERO_LONG_DECIMAL;
  s21_long_decimal long_value_2 = ZERO_LONG_DECIMAL;
  s21_convert_decimal_to_long(value_1, &long_value_1);
  s21_convert_decimal_to_long(value_2, &long_value_2);
  int res = s21_compare_long_decimals(long_value_1, long_value_2);
  return res;
}

int s21_is_less(s21_decimal value_1, s21_decimal value_2) {
  s21_long_decimal long_value_1 = ZERO_LONG_DECIMAL;
  s21_long_decimal long_value_2 = ZERO_LONG_DECIMAL;
  s21_convert_decimal_to_long(value_1, &long_value_1);
  s21_convert_decimal_to_long(value_2, &long_value_2);
  int res = s21_is_first_decimal_less(long_value_1, long_value_2);
  return res;
}

int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2) {
  return s21_is_less(value_1, value_2) || s21_is_equal(value_1, value_2);
}

int s21_is_greater(s21_decimal value_1, s21_decimal value_2) {
  return !s21_is_less_or_equal(value_1, value_2);
}

int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2) {
  return !s21_is_less(value_1, value_2) || s21_is_equal(value_1, value_2);
}

int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2) {
  return !s21_is_equal(value_1, value_2);
}