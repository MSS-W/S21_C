#include "../s21_decimal.h"

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int res = 1;
  if (result != NULL) {
    *result = ZERO_DECIMAL;
    if (!s21_is_decimal_valid(value_1) && !s21_is_decimal_valid(value_2)) {
      s21_long_decimal long_value_1 = ZERO_LONG_DECIMAL;
      s21_long_decimal long_value_2 = ZERO_LONG_DECIMAL;
      s21_long_decimal long_result = ZERO_LONG_DECIMAL;
      s21_convert_decimal_to_long(value_1, &long_value_1);
      s21_convert_decimal_to_long(value_2, &long_value_2);
      s21_decimal_add(long_value_1, long_value_2, &long_result);
      if (s21_convert_long_to_decimal(long_result, result)) {
        res = 0;
      } else {
        if (long_result.parts.sign != 0) res = 2;
      }
    }
  }

  return res;
}

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int res = 1;
  if (result != NULL) {
    *result = ZERO_DECIMAL;
    if (!s21_is_decimal_valid(value_1) && !s21_is_decimal_valid(value_2)) {
      s21_long_decimal long_value_1 = ZERO_LONG_DECIMAL;
      s21_long_decimal long_value_2 = ZERO_LONG_DECIMAL;
      s21_long_decimal long_result = ZERO_LONG_DECIMAL;
      s21_convert_decimal_to_long(value_1, &long_value_1);
      s21_convert_decimal_to_long(value_2, &long_value_2);
      s21_decimal_subtract(long_value_1, long_value_2, &long_result);
      if (s21_convert_long_to_decimal(long_result, result)) {
        res = 0;
      } else {
        if (long_result.parts.sign != 0) res = 2;
      }
    }
  }

  return res;
}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int res = 1;
  if (result != NULL) {
    *result = ZERO_DECIMAL;
    if (!s21_is_decimal_valid(value_1) && !s21_is_decimal_valid(value_2)) {
      s21_long_decimal long_value_1 = ZERO_LONG_DECIMAL;
      s21_long_decimal long_value_2 = ZERO_LONG_DECIMAL;
      s21_long_decimal long_result = ZERO_LONG_DECIMAL;
      s21_convert_decimal_to_long(value_1, &long_value_1);
      s21_convert_decimal_to_long(value_2, &long_value_2);
      if (s21_decimal_multiply(long_value_1, long_value_2, &long_result)) {
        if (s21_convert_long_to_decimal(long_result, result)) {
          res = 0;
        } else {
          if (long_result.parts.sign != 0) res = 2;
        }
      } else if (value_1.parts.sign != value_2.parts.sign) {
        res = 2;
      }
    }
  }
  return res;
}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int res = 1;
  if (result != NULL) {
    *result = ZERO_DECIMAL;
    if (!s21_is_decimal_valid(value_1) && !s21_is_decimal_valid(value_2)) {
      s21_long_decimal long_value_1 = ZERO_LONG_DECIMAL;
      s21_long_decimal long_value_2 = ZERO_LONG_DECIMAL;
      s21_long_decimal long_result = ZERO_LONG_DECIMAL;
      s21_convert_decimal_to_long(value_1, &long_value_1);
      s21_convert_decimal_to_long(value_2, &long_value_2);
      if (s21_decimal_divide(long_value_1, long_value_2, &long_result)) {
        if (s21_convert_long_to_decimal(long_result, result)) {
          res = 0;
        } else {
          if (long_result.parts.sign != 0) res = 2;
        }
      } else {
        res = 3;
      }
    }
  }
  return res;
}