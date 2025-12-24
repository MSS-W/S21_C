#include "../s21_decimal.h"

bool s21_decimal_add(s21_long_decimal first_decimal,
                     s21_long_decimal second_decimal,
                     s21_long_decimal* result_decimal) {
  *result_decimal = ZERO_LONG_DECIMAL;
  s21_normalize_long_decimal(&first_decimal, &second_decimal);
  result_decimal->parts.scale = first_decimal.parts.scale;

  if (first_decimal.parts.sign == second_decimal.parts.sign) {
    s21_add_long_decimal_mantissa(first_decimal, second_decimal,
                                  result_decimal);
    result_decimal->parts.sign = first_decimal.parts.sign;
  } else {
    int comparison_result = 0;
    for (int i = 2; i >= 0 && comparison_result == 0; i--) {
      if (first_decimal.bits[i] > second_decimal.bits[i])
        comparison_result = 1;
      else if (first_decimal.bits[i] < second_decimal.bits[i])
        comparison_result = -1;
    }

    if (comparison_result == 0) {
      result_decimal->bits[0] = 0;
      result_decimal->bits[1] = 0;
      result_decimal->bits[2] = 0;
      result_decimal->parts.sign = 0;
      result_decimal->parts.scale = 0;
      return true;
    }

    s21_long_decimal larger_decimal =
        (comparison_result > 0) ? first_decimal : second_decimal;
    s21_long_decimal smaller_decimal =
        (comparison_result > 0) ? second_decimal : first_decimal;
    result_decimal->parts.sign = larger_decimal.parts.sign;

    s21_subtract_long_decimal_mantissa(larger_decimal, smaller_decimal,
                                       result_decimal);
  }

  return true;
}

bool s21_decimal_subtract(s21_long_decimal first_decimal,
                          s21_long_decimal second_decimal,
                          s21_long_decimal* result_decimal) {
  *result_decimal = ZERO_LONG_DECIMAL;
  s21_normalize_long_decimal(&first_decimal, &second_decimal);
  result_decimal->parts.scale = first_decimal.parts.scale;

  if (first_decimal.parts.sign != second_decimal.parts.sign) {
    s21_long_decimal temp_decimal = second_decimal;
    temp_decimal.parts.sign = !temp_decimal.parts.sign;
    return s21_decimal_add(first_decimal, temp_decimal, result_decimal);
  }

  int comparison_result = 0;
  for (int i = 2; i >= 0 && comparison_result == 0; i--) {
    if (first_decimal.bits[i] > second_decimal.bits[i])
      comparison_result = 1;
    else if (first_decimal.bits[i] < second_decimal.bits[i])
      comparison_result = -1;
  }

  if (comparison_result == 0) {
    result_decimal->bits[0] = 0;
    result_decimal->bits[1] = 0;
    result_decimal->bits[2] = 0;
    result_decimal->parts.sign = 0;
    result_decimal->parts.scale = 0;
    return true;
  }

  s21_long_decimal larger_decimal =
      (comparison_result > 0) ? first_decimal : second_decimal;
  s21_long_decimal smaller_decimal =
      (comparison_result > 0) ? second_decimal : first_decimal;
  result_decimal->parts.sign = (comparison_result > 0)
                                   ? first_decimal.parts.sign
                                   : !second_decimal.parts.sign;

  s21_subtract_long_decimal_mantissa(larger_decimal, smaller_decimal,
                                     result_decimal);

  return true;
}

bool s21_decimal_multiply(s21_long_decimal first_decimal,
                          s21_long_decimal second_decimal,
                          s21_long_decimal* result_decimal) {
  *result_decimal = ZERO_LONG_DECIMAL;
  uint64_t temp[6] = {0};

  for (int i = 0; i < 3; i++) {
    uint64_t carry = 0;
    for (int j = 0; j < 3; j++) {
      uint64_t a = first_decimal.bits[i];
      uint64_t b = second_decimal.bits[j];
      if (a == 0 || b == 0) continue;

      uint64_t low = 0, high = 0;
      uint32_t a_low = a & 0xFFFFFFFF;
      uint32_t a_high = a >> 32;
      uint32_t b_low = b & 0xFFFFFFFF;
      uint32_t b_high = b >> 32;

      uint64_t ll = (uint64_t)a_low * b_low;
      uint64_t lh = (uint64_t)a_low * b_high;
      uint64_t hl = (uint64_t)a_high * b_low;
      uint64_t hh = (uint64_t)a_high * b_high;

      low = ll;
      high = hh;

      uint64_t mid = lh + hl;
      low += (mid << 32);
      high += (mid >> 32);

      int k = i + j;
      uint64_t sum = temp[k] + low + carry;
      carry = (sum < temp[k] || (carry && sum == temp[k])) ? 1 : 0;
      temp[k] = sum;

      if (k + 1 < 6) {
        sum = temp[k + 1] + high + carry;
        carry = (sum < temp[k + 1] || (carry && sum == temp[k + 1])) ? 1 : 0;
        temp[k + 1] = sum;

        for (int m = k + 2; m < 6 && carry; m++) {
          sum = temp[m] + carry;
          carry = (sum < temp[m]) ? 1 : 0;
          temp[m] = sum;
        }
      }
    }
  }

  if (temp[3] || temp[4] || temp[5]) {
    return false;
  }

  result_decimal->bits[0] = temp[0];
  result_decimal->bits[1] = temp[1];
  result_decimal->bits[2] = temp[2];

  uint32_t new_scale = first_decimal.parts.scale + second_decimal.parts.scale;
  if (new_scale > 255) return false;
  result_decimal->parts.scale = new_scale;

  result_decimal->parts.sign =
      (first_decimal.parts.sign != second_decimal.parts.sign) ? 1 : 0;

  return true;
}

bool s21_decimal_divide(s21_long_decimal dividend_decimal,
                        s21_long_decimal divisor_decimal,
                        s21_long_decimal* result_decimal) {
  *result_decimal = ZERO_LONG_DECIMAL;

  if (divisor_decimal.bits[0] == 0 && divisor_decimal.bits[1] == 0 &&
      divisor_decimal.bits[2] == 0) {
    return false;
  }

  uint32_t result_sign =
      (dividend_decimal.parts.sign != divisor_decimal.parts.sign) ? 1 : 0;
  s21_long_decimal abs_dividend = dividend_decimal;
  s21_long_decimal abs_divisor = divisor_decimal;
  abs_dividend.parts.sign = 0;
  abs_divisor.parts.sign = 0;

  s21_normalize_long_decimal(&abs_dividend, &abs_divisor);

  s21_long_decimal quotient = ZERO_LONG_DECIMAL;
  s21_long_decimal remainder = abs_dividend;

  if (abs_dividend.bits[2] < abs_divisor.bits[2] ||
      (abs_dividend.bits[2] == abs_divisor.bits[2] &&
       abs_dividend.bits[1] < abs_divisor.bits[1]) ||
      (abs_dividend.bits[2] == abs_divisor.bits[2] &&
       abs_dividend.bits[1] == abs_divisor.bits[1] &&
       abs_dividend.bits[0] < abs_divisor.bits[0])) {
    quotient.bits[0] = 0;
    quotient.bits[1] = 0;
    quotient.bits[2] = 0;
  } else {
    s21_long_decimal temp_divisor = abs_divisor;
    int shift = 0;

    while (s21_check_bits(temp_divisor, abs_dividend) && shift < 192) {
      s21_shift_long_decimal_left(&temp_divisor, 1);
      shift++;
    }
    if (shift > 0) {
      shift--;
      s21_shift_long_decimal_right(&temp_divisor, 1);
    }

    for (int i = shift; i >= 0; i--) {
      if (s21_check_bits(temp_divisor, remainder)) {
        s21_subtract_long_decimal_mantissa(remainder, temp_divisor, &remainder);
        s21_set_bit_in_long_decimal(&quotient, i);
      }
      s21_shift_long_decimal_right(&temp_divisor, 1);
    }
    *result_decimal = quotient;
  }

  int scale = 0;
  while ((remainder.bits[0] || remainder.bits[1] || remainder.bits[2]) &&
         !(result_decimal->bits[2] & 0xFFF0000000000000ULL) && scale < 30) {
    s21_multiply_long_decimal_by_10(&remainder);
    scale++;

    s21_long_decimal temp_quotient = ZERO_LONG_DECIMAL;
    s21_long_decimal temp_divisor = abs_divisor;
    int temp_shift = 0;

    while (s21_check_bits(temp_divisor, remainder) && temp_shift < 192) {
      s21_shift_long_decimal_left(&temp_divisor, 1);
      temp_shift++;
    }
    if (temp_shift > 0) {
      temp_shift--;
      s21_shift_long_decimal_right(&temp_divisor, 1);
    }

    for (int i = temp_shift; i >= 0; i--) {
      if (s21_check_bits(temp_divisor, remainder)) {
        s21_subtract_long_decimal_mantissa(remainder, temp_divisor, &remainder);
        s21_set_bit_in_long_decimal(&temp_quotient, i);
      }
      s21_shift_long_decimal_right(&temp_divisor, 1);
    }

    s21_multiply_long_decimal_by_10(result_decimal);
    s21_add_long_decimal_mantissa(*result_decimal, temp_quotient,
                                  result_decimal);
    result_decimal->parts.scale = scale;
  }

  result_decimal->parts.sign = result_sign;

  return true;
}

bool s21_check_bits(s21_long_decimal first_value,
                    s21_long_decimal second_value) {
  return (first_value.bits[2] < second_value.bits[2] ||
          (first_value.bits[2] == second_value.bits[2] &&
           first_value.bits[1] < second_value.bits[1]) ||
          (first_value.bits[2] == second_value.bits[2] &&
           first_value.bits[1] == second_value.bits[1] &&
           first_value.bits[0] <= second_value.bits[0]));
}