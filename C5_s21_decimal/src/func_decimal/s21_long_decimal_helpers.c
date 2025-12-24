#include "../s21_decimal.h"

void s21_normalize_long_decimal(s21_long_decimal* decimal_1,
                                s21_long_decimal* decimal_2) {
  int scale_difference =
      (int)decimal_1->parts.scale - (int)decimal_2->parts.scale;

  if (scale_difference > 0) {
    while (scale_difference > 0 && decimal_2->parts.scale < 28) {
      s21_multiply_long_decimal_by_10(decimal_2);
      scale_difference--;
    }
  } else if (scale_difference < 0) {
    scale_difference = -scale_difference;
    while (scale_difference > 0 && decimal_1->parts.scale < 28) {
      s21_multiply_long_decimal_by_10(decimal_1);
      scale_difference--;
    }
  }
}

void s21_multiply_long_decimal_by_10(s21_long_decimal* decimal) {
  s21_long_decimal decimal_ten = s21_initialize_long_decimal(10, 0, 0, 0, 0);
  s21_decimal_multiply(*decimal, decimal_ten, decimal);
  decimal->parts.scale++;
}

void s21_subtract_long_decimal_mantissa(s21_long_decimal decimal_1,
                                        s21_long_decimal decimal_2,
                                        s21_long_decimal* result) {
  uint64_t borrow = 0;

  if (decimal_1.parts.mantissa_low < decimal_2.parts.mantissa_low + borrow) {
    result->bits[0] =
        0xFFFFFFFFFFFFFFFF -
        (decimal_2.parts.mantissa_low + borrow - decimal_1.parts.mantissa_low) +
        1;
    borrow = 1;
  } else {
    result->bits[0] =
        decimal_1.parts.mantissa_low - (decimal_2.parts.mantissa_low + borrow);
    borrow = 0;
  }

  if (decimal_1.parts.mantissa_mid < decimal_2.parts.mantissa_mid + borrow) {
    result->bits[1] =
        0xFFFFFFFFFFFFFFFF -
        (decimal_2.parts.mantissa_mid + borrow - decimal_1.parts.mantissa_mid) +
        1;
    borrow = 1;
  } else {
    result->bits[1] =
        decimal_1.parts.mantissa_mid - (decimal_2.parts.mantissa_mid + borrow);
    borrow = 0;
  }

  result->bits[2] =
      decimal_1.parts.mantissa_high - (decimal_2.parts.mantissa_high + borrow);
}

void s21_add_long_decimal_mantissa(s21_long_decimal decimal_1,
                                   s21_long_decimal decimal_2,
                                   s21_long_decimal* result) {
  uint64_t carry = 0;

  result->bits[0] = decimal_1.parts.mantissa_low + decimal_2.parts.mantissa_low;
  if (result->bits[0] < decimal_1.parts.mantissa_low) {
    carry = 1;
  }

  result->bits[1] =
      decimal_1.parts.mantissa_mid + decimal_2.parts.mantissa_mid + carry;
  if (result->bits[1] < decimal_1.parts.mantissa_mid ||
      (carry && result->bits[1] == decimal_1.parts.mantissa_mid)) {
    carry = 1;
  } else {
    carry = 0;
  }

  result->bits[2] =
      decimal_1.parts.mantissa_high + decimal_2.parts.mantissa_high + carry;
}

uint64_t s21_divide_long_decimal_by_10(s21_long_decimal* decimal) {
  uint64_t remainder = 0;
  uint64_t bit_position;
  uint64_t result_high = 0;
  uint64_t result_mid = 0;
  uint64_t result_low = 0;
  uint64_t current_high = decimal->parts.mantissa_high;
  uint64_t current_mid = decimal->parts.mantissa_mid;
  uint64_t current_low = decimal->parts.mantissa_low;

  for (bit_position = 63; bit_position != 0xFFFFFFFFFFFFFFFF; bit_position--) {
    remainder = (remainder << 1) | ((current_high >> bit_position) & 1);
    if (remainder >= 10) {
      remainder -= 10;
      result_high |= (1ULL << bit_position);
    }
  }
  for (bit_position = 63; bit_position != 0xFFFFFFFFFFFFFFFF; bit_position--) {
    remainder = (remainder << 1) | ((current_mid >> bit_position) & 1);
    if (remainder >= 10) {
      remainder -= 10;
      result_mid |= (1ULL << bit_position);
    }
  }
  for (bit_position = 63; bit_position != 0xFFFFFFFFFFFFFFFF; bit_position--) {
    remainder = (remainder << 1) | ((current_low >> bit_position) & 1);
    if (remainder >= 10) {
      remainder -= 10;
      result_low |= (1ULL << bit_position);
    }
  }

  decimal->parts.mantissa_high = result_high;
  decimal->parts.mantissa_mid = result_mid;
  decimal->parts.mantissa_low = result_low;
  return remainder;
}

void s21_shift_long_decimal_left(s21_long_decimal* decimal, int bits) {
  int word_shift = bits / 64;
  int bit_shift = bits % 64;

  if (word_shift >= 3) {
    decimal->bits[0] = 0;
    decimal->bits[1] = 0;
    decimal->bits[2] = 0;
    return;
  }

  for (int i = 2; i >= 0; i--) {
    if (i >= word_shift) {
      decimal->bits[i] = (i - word_shift >= 0)
                             ? (decimal->bits[i - word_shift] << bit_shift)
                             : 0;
      if (bit_shift && i - word_shift - 1 >= 0) {
        decimal->bits[i] |=
            (decimal->bits[i - word_shift - 1] >> (64 - bit_shift));
      }
    } else {
      decimal->bits[i] = 0;
    }
  }
}

void s21_set_bit_in_long_decimal(s21_long_decimal* decimal, int position) {
  int word = position / 64;
  int bit = position % 64;
  if (word < 3) {
    decimal->bits[word] |= (1ULL << bit);
  }
}

void s21_shift_long_decimal_right(s21_long_decimal* decimal, int bits) {
  int word_shift = bits / 64;
  int bit_shift = bits % 64;

  if (word_shift >= 3) {
    decimal->bits[0] = 0;
    decimal->bits[1] = 0;
    decimal->bits[2] = 0;
    return;
  }

  for (int i = 0; i < 3; i++) {
    if (i + word_shift < 3) {
      decimal->bits[i] = decimal->bits[i + word_shift] >> bit_shift;
      if (bit_shift && i + word_shift + 1 < 3) {
        decimal->bits[i] |=
            (decimal->bits[i + word_shift + 1] << (64 - bit_shift));
      }
    } else {
      decimal->bits[i] = 0;
    }
  }
}