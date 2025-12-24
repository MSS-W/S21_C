#include "../s21_decimal.h"

int s21_compare_long_decimals(s21_long_decimal value_1,
                              s21_long_decimal value_2) {
  int result = 0;

  if (value_1.parts.sign == value_2.parts.sign) {
    s21_normalize_long_decimal(&value_1, &value_2);

    if (value_1.parts.mantissa_high == value_2.parts.mantissa_high &&
        value_1.parts.mantissa_mid == value_2.parts.mantissa_mid &&
        value_1.parts.mantissa_low == value_2.parts.mantissa_low) {
      result = 1;
    }
  }

  return result;
}

int s21_is_first_decimal_less(s21_long_decimal value_1,
                              s21_long_decimal value_2) {
  int result = 0;

  if (value_1.parts.sign != value_2.parts.sign) {
    result = value_1.parts.sign > value_2.parts.sign;
  } else {
    s21_normalize_long_decimal(&value_1, &value_2);

    if (value_1.parts.mantissa_high < value_2.parts.mantissa_high) {
      result = 1;
    } else if (value_1.parts.mantissa_high == value_2.parts.mantissa_high) {
      if (value_1.parts.mantissa_mid < value_2.parts.mantissa_mid) {
        result = 1;
      } else if (value_1.parts.mantissa_mid == value_2.parts.mantissa_mid) {
        if (value_1.parts.mantissa_low < value_2.parts.mantissa_low) {
          result = 1;
        }
      }
    }

    if (value_1.parts.sign == 1) {
      result = !result;
    }
  }
  return result;
}