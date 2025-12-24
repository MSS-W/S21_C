#include "../s21_decimal.h"

int s21_floor(s21_decimal value, s21_decimal* result) {
  int res = 1;
  if (!s21_is_decimal_valid(value) && result != NULL) {
    res = 0;
    if (value.parts.sign == 0) {
      s21_truncate(value, result);
    } else {
      s21_truncate(value, result);
      s21_add_mantissa_values(*result, ONE_DECIMAL, result);
    }
  }
  return res;
}

int s21_round(s21_decimal value, s21_decimal* result) {
  int res = 1;
  if (!s21_is_decimal_valid(value) && result != NULL) {
    res = 0;
    s21_decimal integer_part = ZERO_DECIMAL;
    s21_decimal fractional_part = ZERO_DECIMAL;
    s21_decimal half_dec = HALF_DECIMAL;
    s21_truncate(value, &integer_part);
    *result = integer_part;
    s21_adjust_scale(&value, &integer_part);
    s21_subtract_mantissa_values(value, integer_part, &fractional_part);
    fractional_part.parts.scale = value.parts.scale;
    if (value.parts.sign == 0) {
      if (s21_is_greater_or_equal(fractional_part, half_dec)) {
        s21_add_mantissa_values(*result, ONE_DECIMAL, result);
      }
    } else {
      if (s21_is_greater(fractional_part, half_dec)) {
        s21_add_mantissa_values(*result, ONE_DECIMAL, result);
      }
    }
  }
  return res;
}

int s21_truncate(s21_decimal value, s21_decimal* result) {
  int res = 1;
  if (!s21_is_decimal_valid(value) && result != NULL) {
    res = 0;
    *result = value;
    while (result->parts.scale != 0) {
      s21_divide_integer(result, 10);
      result->parts.scale--;
    }
  }
  return res;
}

int s21_negate(s21_decimal value, s21_decimal* result) {
  int res = 1;
  if (!s21_is_decimal_valid(value) && result != NULL) {
    res = 0;
    *result = ZERO_DECIMAL;
    result->parts.mantissa_low = value.parts.mantissa_low;
    result->parts.mantissa_mid = value.parts.mantissa_mid;
    result->parts.mantissa_high = value.parts.mantissa_high;
    result->parts.scale = value.parts.scale;
    result->parts.sign = !value.parts.sign;
  }
  return res;
}