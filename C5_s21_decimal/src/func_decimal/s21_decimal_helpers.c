#include "../s21_decimal.h"

s21_decimal s21_initialize_decimal(uint32_t low_mantissa, uint32_t mid_mantissa,
                                   uint32_t high_mantissa,
                                   uint32_t decimal_scale, uint32_t sign_bit) {
  s21_decimal decimal_value = ZERO_DECIMAL;
  decimal_value.parts.mantissa_low = low_mantissa;
  decimal_value.parts.mantissa_mid = mid_mantissa;
  decimal_value.parts.mantissa_high = high_mantissa;
  decimal_value.parts.scale = decimal_scale;
  decimal_value.parts.sign = sign_bit;
  decimal_value.parts.bit_space_scale = 0;
  decimal_value.parts.bit_space_sign = 0;
  return decimal_value;
}

void s21_divide_integer(s21_decimal* decimal_value, int64_t divisor) {
  uint64_t remainder = 0;
  uint64_t divider = divisor;

  remainder = decimal_value->parts.mantissa_high % divider;
  decimal_value->parts.mantissa_high /= divider;

  remainder = (remainder << 32) | decimal_value->parts.mantissa_mid;
  decimal_value->parts.mantissa_mid = (uint32_t)(remainder / divider);
  remainder = remainder % divider;

  remainder = (remainder << 32) | decimal_value->parts.mantissa_low;
  decimal_value->parts.mantissa_low = (uint32_t)(remainder / divider);
  remainder = remainder % divider;
}

int s21_is_decimal_valid(s21_decimal decimal_value) {
  int result = 0;
  if (decimal_value.parts.bit_space_scale != 0 ||
      decimal_value.parts.bit_space_sign != 0 ||
      decimal_value.parts.scale > 28 ||
      (decimal_value.parts.sign != 0 && decimal_value.parts.sign != 1)) {
    result = 1;
  }
  return result;
}

void s21_adjust_scale(s21_decimal* decimal_1, s21_decimal* decimal_2) {
  while (decimal_1->parts.scale != decimal_2->parts.scale) {
    s21_multiply_by_ten(decimal_2);
  }
}

int s21_multiply_by_ten(s21_decimal* decimal_value) {
  int result = 1;
  if (decimal_value->parts.scale < 28) {
    uint64_t low = (uint64_t)decimal_value->parts.mantissa_low * 10;
    uint64_t mid =
        (uint64_t)decimal_value->parts.mantissa_mid * 10 + (low >> 32);
    uint64_t high =
        (uint64_t)decimal_value->parts.mantissa_high * 10 + (mid >> 32);

    if (high >> 32 == 0) {
      decimal_value->parts.mantissa_low = low & UINT32_MAX;
      decimal_value->parts.mantissa_mid = mid & UINT32_MAX;
      decimal_value->parts.mantissa_high = high & UINT32_MAX;
      decimal_value->parts.scale++;
      result = 0;
    }
  }
  return result;
}

int s21_add_mantissa_values(s21_decimal decimal_1, s21_decimal decimal_2,
                            s21_decimal* result) {
  uint64_t carry = 0;
  uint64_t sum =
      (uint64_t)decimal_1.parts.mantissa_low + decimal_2.parts.mantissa_low;
  result->parts.mantissa_low = sum & UINT32_MAX;
  carry = sum >> 32;

  sum = (uint64_t)decimal_1.parts.mantissa_mid + decimal_2.parts.mantissa_mid +
        carry;
  result->parts.mantissa_mid = sum & UINT32_MAX;
  carry = sum >> 32;

  sum = (uint64_t)decimal_1.parts.mantissa_high +
        decimal_2.parts.mantissa_high + carry;
  result->parts.mantissa_high = sum & UINT32_MAX;
  carry = sum >> 32;

  return carry != 0;
}

int s21_subtract_mantissa_values(s21_decimal decimal_1, s21_decimal decimal_2,
                                 s21_decimal* result) {
  uint64_t borrow = 0;
  uint64_t diff =
      (uint64_t)decimal_1.parts.mantissa_low - decimal_2.parts.mantissa_low;
  result->parts.mantissa_low = diff & UINT32_MAX;
  borrow = (diff >> 32) & 1;

  diff = (uint64_t)decimal_1.parts.mantissa_mid - decimal_2.parts.mantissa_mid -
         borrow;
  result->parts.mantissa_mid = diff & UINT32_MAX;
  borrow = (diff >> 32) & 1;

  diff = (uint64_t)decimal_1.parts.mantissa_high -
         decimal_2.parts.mantissa_high - borrow;
  result->parts.mantissa_high = diff & UINT32_MAX;
  borrow = (diff >> 32) & 1;

  return borrow != 0;
}