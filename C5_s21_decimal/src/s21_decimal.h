#ifndef SRC_S21_DECIMAL_H
#define SRC_S21_DECIMAL_H

#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

// -------------------------
// Константные значения decimal
// -------------------------

#define HALF_DECIMAL /* Вспомогательная константа */ \
  ((s21_decimal){.parts = {.mantissa_low = 5,                                \
                           .mantissa_mid = 0,                                \
                           .mantissa_high = 0,                               \
                           .bit_space_scale = 0,                             \
                           .scale = 1,                                       \
                           .bit_space_sign = 0,                              \
                           .sign = 0}})

#define ZERO_DECIMAL /* Вспомогательная константа */ \
  ((s21_decimal){.parts = {.mantissa_low = 0,                                \
                           .mantissa_mid = 0,                                \
                           .mantissa_high = 0,                               \
                           .bit_space_scale = 0,                             \
                           .scale = 0,                                       \
                           .bit_space_sign = 0,                              \
                           .sign = 0}})

#define ONE_DECIMAL /* Вспомогательная константа */ \
  ((s21_decimal){.parts = {.mantissa_low = 1,                               \
                           .mantissa_mid = 0,                               \
                           .mantissa_high = 0,                              \
                           .bit_space_scale = 0,                            \
                           .scale = 0,                                      \
                           .bit_space_sign = 0,                             \
                           .sign = 0}})

#define MAX_DECIMAL /* Вспомогательная константа */ \
  ((s21_decimal){.parts = {.mantissa_low = UINT32_MAX,                      \
                           .mantissa_mid = UINT32_MAX,                      \
                           .mantissa_high = UINT32_MAX,                     \
                           .bit_space_scale = 0,                            \
                           .scale = 0,                                      \
                           .bit_space_sign = 0,                             \
                           .sign = 0}})

#define ONE_LONG_DECIMAL /* Вспомогательная константа */ \
  ((s21_long_decimal){.parts = {.mantissa_low = 1,                               \
                                .mantissa_mid = 0,                               \
                                .mantissa_high = 0,                              \
                                .bit_space_scale = 0,                            \
                                .scale = 0,                                      \
                                .bit_space_sign = 0,                             \
                                .sign = 0}})

#define ZERO_LONG_DECIMAL /* Вспомогательная константа */ \
  ((s21_long_decimal){.parts = {.mantissa_low = 0,                                \
                                .mantissa_mid = 0,                                \
                                .mantissa_high = 0,                               \
                                .bit_space_scale = 0,                             \
                                .scale = 0,                                       \
                                .bit_space_sign = 0,                              \
                                .sign = 0}})

#define TESTFAIL /* Тестовые значения */ \
  ((s21_decimal){.parts = {.mantissa_low = 0,            \
                           .mantissa_mid = 0,            \
                           .mantissa_high = 0,           \
                           .bit_space_scale = 2,         \
                           .scale = 29,                  \
                           .bit_space_sign = 5,          \
                           .sign = -1}})

#define TESTFAIL2 /* Тестовые значения */ \
  ((s21_decimal){.parts = {.mantissa_low = 0,             \
                           .mantissa_mid = 0,             \
                           .mantissa_high = 0,            \
                           .bit_space_scale = 0,          \
                           .scale = 29,                   \
                           .bit_space_sign = 5,           \
                           .sign = -1}})

// -------------------------
// Типы данных
// -------------------------

typedef union {
  struct {
    uint64_t mantissa_low : 64;
    uint64_t mantissa_mid : 64;
    uint64_t mantissa_high : 64;
    uint32_t bit_space_scale : 16;
    uint32_t scale : 8;
    uint32_t bit_space_sign : 7;
    uint32_t sign : 1;
  } parts;
  uint64_t bits[3];
} s21_long_decimal;

typedef union {
  struct {
    uint32_t mantissa_low : 32;
    uint32_t mantissa_mid : 32;
    uint32_t mantissa_high : 32;
    uint32_t bit_space_scale : 16;
    uint32_t scale : 8;
    uint32_t bit_space_sign : 7;
    uint32_t sign : 1;
  } parts;
  uint32_t bits[4];
} s21_decimal;

// -------------------------
// ОБЯЗАТЕЛЬНЫЕ функции по заданию
// -------------------------

// Арифметика
int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

// Сравнение
int s21_is_less(s21_decimal value_1, s21_decimal value_2);
int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_greater(s21_decimal value_1, s21_decimal value_2);
int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2);

// Округление и знак
int s21_floor(s21_decimal value, s21_decimal *result);
int s21_round(s21_decimal value, s21_decimal *result);
int s21_truncate(s21_decimal value, s21_decimal *result);
int s21_negate(s21_decimal value, s21_decimal *result);

// Преобразование типов
int s21_from_int_to_decimal(int src, s21_decimal *dst);
int s21_from_float_to_decimal(float src, s21_decimal *dst);
int s21_from_decimal_to_int(s21_decimal src, int *dst);
int s21_from_decimal_to_float(s21_decimal src, float *dst);

// -------------------------
// ВСПОМОГАТЕЛЬНЫЕ функции
// -------------------------

s21_decimal s21_initialize_decimal(uint32_t low, uint32_t mid, uint32_t high,
                                   uint32_t scale, uint32_t sign);
void s21_adjust_scale(s21_decimal *value_1, s21_decimal *value_2);
int s21_multiply_by_ten(s21_decimal *value);
int s21_add_mantissa_values(s21_decimal value_1, s21_decimal value_2,
                            s21_decimal *result);
int s21_subtract_mantissa_values(s21_decimal value_1, s21_decimal value_2,
                                 s21_decimal *result);
int s21_is_decimal_valid(s21_decimal value);
void s21_divide_integer(s21_decimal *value, int64_t n);

// Работа с long decimal (внутреннее представление для точных операций)
bool s21_decimal_add(s21_long_decimal value_1, s21_long_decimal value_2,
                     s21_long_decimal *result);
bool s21_decimal_subtract(s21_long_decimal value_1, s21_long_decimal value_2,
                          s21_long_decimal *result);
bool s21_decimal_multiply(s21_long_decimal value_1, s21_long_decimal value_2,
                          s21_long_decimal *result);
bool s21_decimal_divide(s21_long_decimal value_1, s21_long_decimal value_2,
                        s21_long_decimal *result);

int s21_compare_long_decimals(s21_long_decimal value_1,
                              s21_long_decimal value_2);
int s21_is_first_decimal_less(s21_long_decimal value_1,
                              s21_long_decimal value_2);

void s21_round_long_decimal_result(s21_long_decimal *value);
s21_long_decimal s21_initialize_long_decimal(uint64_t low, uint64_t mid,
                                             uint64_t high, uint32_t scale,
                                             uint32_t sign);
void s21_convert_decimal_to_long(s21_decimal value,
                                 s21_long_decimal *long_value);
bool s21_convert_long_to_decimal(s21_long_decimal value, s21_decimal *result);
void s21_normalize_long_decimal(s21_long_decimal *value_1,
                                s21_long_decimal *value_2);
void s21_add_long_decimal_mantissa(s21_long_decimal value_1,
                                   s21_long_decimal value_2,
                                   s21_long_decimal *result);
void s21_subtract_long_decimal_mantissa(s21_long_decimal value_1,
                                        s21_long_decimal value_2,
                                        s21_long_decimal *result);

void s21_multiply_long_decimal_by_10(s21_long_decimal *value);
uint64_t s21_divide_long_decimal_by_10(s21_long_decimal *value);
void s21_shift_long_decimal_left(s21_long_decimal *value, int bits);
void s21_set_bit_in_long_decimal(s21_long_decimal *value, int position);
void s21_shift_long_decimal_right(s21_long_decimal *value, int bits);
bool s21_check_bits(s21_long_decimal value_1, s21_long_decimal value_2);

#endif  // SRC_S21_DECIMAL_H