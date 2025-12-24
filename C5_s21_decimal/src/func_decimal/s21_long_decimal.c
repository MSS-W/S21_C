#include "../s21_decimal.h"

s21_long_decimal s21_initialize_long_decimal(uint64_t low, uint64_t mid,
                                             uint64_t high, uint32_t scale,
                                             uint32_t sign) {
  s21_long_decimal decimal = ZERO_LONG_DECIMAL;
  decimal.parts.mantissa_low = low;
  decimal.parts.mantissa_mid = mid;
  decimal.parts.mantissa_high = high;
  decimal.parts.scale = scale;
  decimal.parts.sign = sign;
  decimal.parts.bit_space_scale = 0;
  decimal.parts.bit_space_sign = 0;
  return decimal;
}

void s21_convert_decimal_to_long(s21_decimal decimal_value,
                                 s21_long_decimal* long_decimal_value) {
  *long_decimal_value = ZERO_LONG_DECIMAL;
  long_decimal_value->parts.mantissa_low =
      (uint64_t)decimal_value.parts.mantissa_mid << 32 |
      decimal_value.parts.mantissa_low;
  long_decimal_value->parts.mantissa_mid =
      (uint64_t)decimal_value.parts.mantissa_high;
  long_decimal_value->parts.mantissa_high = 0;
  long_decimal_value->parts.scale = decimal_value.parts.scale;
  long_decimal_value->parts.sign = decimal_value.parts.sign;
}

bool s21_convert_long_to_decimal(s21_long_decimal long_decimal_value,
                                 s21_decimal* decimal_result) {
  if (decimal_result == NULL) return false;
  *decimal_result = ZERO_DECIMAL;
  while (long_decimal_value.parts.scale > 28) {
    if (long_decimal_value.parts.scale > 29) {
      s21_divide_long_decimal_by_10(&long_decimal_value);
      long_decimal_value.parts.scale--;
    } else {
      s21_round_long_decimal_result(&long_decimal_value);
    }
  }
  while (true) {
    if (long_decimal_value.parts.mantissa_high == 0) {
      uint32_t high_half_of_mid = (long_decimal_value.parts.mantissa_mid >> 32);
      if (high_half_of_mid == 0) {
        if (long_decimal_value.parts.mantissa_low == 0 &&
            long_decimal_value.parts.mantissa_mid == 0) {
          *decimal_result = ZERO_DECIMAL;
          return true;
        }
        decimal_result->parts.sign = long_decimal_value.parts.sign;
        decimal_result->parts.mantissa_high =
            long_decimal_value.parts.mantissa_mid;
        decimal_result->parts.mantissa_mid =
            long_decimal_value.parts.mantissa_low >> 32;
        decimal_result->parts.mantissa_low =
            long_decimal_value.parts.mantissa_low | 0UL;
        decimal_result->parts.scale = long_decimal_value.parts.scale;
        return true;
      }
    }
    if (long_decimal_value.parts.scale == 0) return false;
    s21_round_long_decimal_result(&long_decimal_value);
  }
  return false;
}

void s21_round_long_decimal_result(s21_long_decimal* long_decimal_value) {
  uint64_t remainder = 0;
  int check_bit = 0;
  remainder = s21_divide_long_decimal_by_10(long_decimal_value);
  long_decimal_value->parts.scale--;
  check_bit = (int)long_decimal_value->parts.mantissa_low & 1;
  if (remainder > 5UL) {
    s21_add_long_decimal_mantissa(*long_decimal_value, ONE_LONG_DECIMAL,
                                  long_decimal_value);
  } else if (remainder == 5UL) {
    if (check_bit) {
      s21_add_long_decimal_mantissa(*long_decimal_value, ONE_LONG_DECIMAL,
                                    long_decimal_value);
    }
  }
  s21_long_decimal temp_decimal = *long_decimal_value;
  remainder = s21_divide_long_decimal_by_10(&temp_decimal);
  if (remainder == 0) {
    s21_divide_long_decimal_by_10(long_decimal_value);
    long_decimal_value->parts.scale--;
  }
}
