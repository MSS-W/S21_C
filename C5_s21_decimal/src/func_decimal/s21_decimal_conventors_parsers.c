#include "../s21_decimal.h"

int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  int res = 1;
  if (dst != NULL) {
    *dst = s21_initialize_decimal(0, 0, 0, 0, 0);
    if (src < 0) {
      dst->parts.sign = 1;
      if (src == INT32_MIN) {
        dst->parts.mantissa_low = (uint32_t)(-(INT32_MIN + 1)) + 1;

      } else {
        src = -src;
        dst->parts.mantissa_low = (uint32_t)src;
      }
    } else {
      dst->parts.mantissa_low = (uint32_t)src;
    }
    res = 0;
  }
  return res;
}

int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  int res = 1;

  if (!s21_is_decimal_valid(src) && dst != NULL) {
    s21_truncate(src, &src);
    if (src.parts.mantissa_mid == 0 && src.parts.mantissa_high == 0) {
      uint32_t value = src.parts.mantissa_low;

      if (value <= (uint32_t)INT32_MAX) {
        if (src.parts.sign) {
          *dst = -(int)value;
        } else {
          *dst = (int)value;
        }
        res = 0;
      } else if (value == (uint32_t)INT32_MAX + 1 && src.parts.sign) {
        *dst = INT32_MIN;
        res = 0;
      }
    }
  }
  return res;
}
int s21_from_float_to_decimal(float src, s21_decimal *dst) {
  int res = 1;
  int flag = 0;
  if (dst && !isinf(src) && !isnan(src)) {
    *dst = s21_initialize_decimal(0, 0, 0, 0, 0);
    if (src == 0) {
      res = 0;
    } else {
      dst->parts.sign = (src < 0) ? 1 : 0;
      double temp = fabs(src);
      int scale = 0;

      while (temp < 9999999.0 && scale < 28) {
        temp *= 10;
        scale++;
        if ((int)temp != 0) {
          flag = 1;
        }
      }
      if (scale != 0 && temp > 9999999.0) {
        temp /= 10;
        scale--;
      }
      int count = 0;
      while (temp > 9999999.0 && count < 22) {
        temp /= 10;
        count++;
        if ((int)temp <= 9999999) {
          flag = 1;
        }
      }
      if (flag == 1) {
        temp = round(temp);
        if (temp <= 79228162514264337593543950335.0) {
          uint64_t mantissa = (uint64_t)temp;
          dst->parts.mantissa_low = mantissa & 0xFFFFFFFF;
          dst->parts.mantissa_mid = (mantissa >> 32) & 0xFFFFFFFF;
          dst->parts.mantissa_high = 0;
          while (count != 0) {
            s21_multiply_by_ten(dst);
            count--;
          }
          dst->parts.scale = scale;
          res = 0;
        }
      }
    }
  }
  return res;
}

int s21_from_decimal_to_float(s21_decimal src, float *dst) {
  int res = 1;
  if (dst != NULL && !s21_is_decimal_valid(src)) {
    double temp = 0;
    for (int i = 0; i < 32; i++) {
      if ((src.parts.mantissa_low & (1 << i)) != 0) {
        temp += pow(2, i);
      }
    }
    for (int i = 0; i < 32; i++) {
      if ((src.parts.mantissa_mid & (1 << i)) != 0) {
        temp += pow(2, i + 32);
      }
    }
    for (int i = 0; i < 32; i++) {
      if ((src.parts.mantissa_high & (1 << i)) != 0) {
        temp += pow(2, i + 64);
      }
    }

    int scale = src.parts.scale;
    if (scale > 0) {
      for (int i = 0; i < scale; i++) {
        temp /= 10.0;
      }
    }

    if (src.parts.sign) {
      temp = -temp;
    }

    *dst = (float)temp;
    res = 0;
  }
  return res;
}