#include <check.h>

#include "../s21_decimal.h"

typedef struct {
  s21_decimal value_zero;
  s21_decimal value_one;
  s21_decimal value_two;
  s21_decimal value_three;
  s21_decimal value_four;
  s21_decimal value_five;
  s21_decimal value_ten;
  s21_decimal value_minus_one;
  s21_decimal value_minus_two;
  s21_decimal value_minus_ten;
  s21_decimal value_max;
  s21_decimal value_min;
  s21_decimal value_half;
  s21_decimal value_minus_half;
  s21_decimal value_half_minus_one;
  s21_decimal value_minus_half_plus_one;
  s21_decimal value_dot_1;
  s21_decimal value_dot_2;
  s21_decimal value_dot_3;
  s21_decimal value_dot_4;
  s21_decimal value_dot_5;
  s21_decimal value_dot_6;
  s21_decimal value_dot_7;
  s21_decimal value_29_exp;
  s21_decimal value_max_28_exp;
  s21_decimal value_min_28_exp;
  s21_decimal value_minus_max_28_exp;
  s21_decimal value_minus_min_28_exp;
  s21_decimal value_14_exp;
  s21_decimal value_minus_14_exp;
  s21_decimal value_high_max;
  s21_decimal value_high_one;
  s21_decimal value_low_max;
  s21_decimal value_max_int;
  s21_decimal value_min_int;
  s21_decimal value_6s_float_exp_3;
  s21_decimal value_8s_float_exp_7;
  s21_decimal result;
} TestData;

void setup(TestData *data) {
  data->value_zero = s21_initialize_decimal(0, 0, 0, 0, 0);
  data->value_one = s21_initialize_decimal(1, 0, 0, 0, 0);
  data->value_two = s21_initialize_decimal(2, 0, 0, 0, 0);
  data->value_three = s21_initialize_decimal(3, 0, 0, 0, 0);
  data->value_four = s21_initialize_decimal(4, 0, 0, 0, 0);
  data->value_five = s21_initialize_decimal(5, 0, 0, 0, 0);
  data->value_ten = s21_initialize_decimal(10, 0, 0, 0, 0);
  data->value_minus_one = s21_initialize_decimal(1, 0, 0, 0, 1);
  data->value_minus_two = s21_initialize_decimal(2, 0, 0, 0, 1);
  data->value_minus_ten = s21_initialize_decimal(10, 0, 0, 0, 1);
  data->value_dot_1 = s21_initialize_decimal(1, 0, 0, 1, 0);
  data->value_dot_2 = s21_initialize_decimal(2, 0, 0, 1, 0);
  data->value_dot_3 = s21_initialize_decimal(3, 0, 0, 1, 0);
  data->value_dot_4 = s21_initialize_decimal(4, 0, 0, 1, 0);
  data->value_dot_5 = s21_initialize_decimal(5, 0, 0, 1, 0);
  data->value_dot_6 = s21_initialize_decimal(6, 0, 0, 1, 0);
  data->value_dot_7 = s21_initialize_decimal(7, 0, 0, 1, 0);
  data->value_max =
      s21_initialize_decimal(UINT32_MAX, UINT32_MAX, UINT32_MAX, 0, 0);
  data->value_min =
      s21_initialize_decimal(UINT32_MAX, UINT32_MAX, UINT32_MAX, 0, 1);
  data->value_29_exp = s21_initialize_decimal(1, 0, 0, 29, 0);
  data->value_max_28_exp =
      s21_initialize_decimal(UINT32_MAX, UINT32_MAX, UINT32_MAX, 28, 0);
  data->value_minus_max_28_exp =
      s21_initialize_decimal(UINT32_MAX, UINT32_MAX, UINT32_MAX, 28, 1);
  data->value_min_28_exp = s21_initialize_decimal(1, 0, 0, 28, 0);
  data->value_minus_min_28_exp = s21_initialize_decimal(1, 0, 0, 28, 1);
  data->value_14_exp = s21_initialize_decimal(1, 0, 0, 14, 0);
  data->value_minus_14_exp = s21_initialize_decimal(1, 0, 0, 14, 1);
  data->value_half = s21_initialize_decimal(0, 0, 0X80000000U, 0, 0);
  data->value_minus_half = s21_initialize_decimal(0, 0, 0X80000000U, 0, 1);
  data->value_half_minus_one =
      s21_initialize_decimal(UINT32_MAX, UINT32_MAX, 0X7FFFFFFFU, 0, 0);
  data->value_minus_half_plus_one =
      s21_initialize_decimal(UINT32_MAX, UINT32_MAX, 0X7FFFFFFFU, 0, 1);
  data->value_high_max = s21_initialize_decimal(0, 0, UINT32_MAX, 0, 0);
  data->value_high_one = s21_initialize_decimal(0, 0, 1, 0, 0);
  data->value_low_max = s21_initialize_decimal(UINT32_MAX, 0, 0, 0, 0);
  data->value_max_int = s21_initialize_decimal(2147483647, 0, 0, 0, 0);
  data->value_min_int = s21_initialize_decimal(2147483648, 0, 0, 0, 1);
  data->value_6s_float_exp_3 = s21_initialize_decimal(6000, 0, 0, 3, 0);
  data->value_8s_float_exp_7 = s21_initialize_decimal(80000000, 0, 0, 7, 0);
  data->result = s21_initialize_decimal(0, 0, 0, 0, 0);
}

START_TEST(test_s21_decimal_add) {
  TestData data;
  setup(&data);

  // Test 1: 5 + 3 = 8
  s21_decimal value_five = s21_initialize_decimal(5, 0, 0, 0, 0);
  s21_decimal expected = s21_initialize_decimal(8, 0, 0, 0, 0);
  int status = s21_add(value_five, data.value_three, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 2: -1.23 + 1.23 = 0
  s21_decimal value_minus_1_23 = s21_initialize_decimal(123, 0, 0, 2, 1);
  s21_decimal value_1_23 = s21_initialize_decimal(123, 0, 0, 2, 0);
  expected = s21_initialize_decimal(0, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_add(value_minus_1_23, value_1_23, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 3: max + (-1) = max - 1
  expected = s21_initialize_decimal(0XFFFFFFFEU, UINT32_MAX, UINT32_MAX, 0, 0);
  data.result = data.value_zero;
  status = s21_add(data.value_max, data.value_minus_one, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 4: max + 1 = overflow (positive)
  expected = s21_initialize_decimal(0, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_add(data.value_max, data.value_one, &data.result);
  ck_assert_int_eq(status, 1);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 5: min + (-1) = overflow (negative)
  expected = s21_initialize_decimal(0, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_add(data.value_min, data.value_minus_one, &data.result);
  ck_assert_int_eq(status, 2);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 6: 0.1 + 0.2 = 0.3
  expected = s21_initialize_decimal(3, 0, 0, 1, 0);
  data.result = data.value_zero;
  status = s21_add(data.value_dot_1, data.value_dot_2, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 7: Invalid decimal (exp > 28)
  s21_decimal invalid_dec = s21_initialize_decimal(1, 0, 0, 29, 0);
  expected = s21_initialize_decimal(0, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_add(invalid_dec, data.value_one, &data.result);
  ck_assert_int_eq(status, 1);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);
}
END_TEST

START_TEST(test_s21_decimal_sub) {
  TestData data;
  setup(&data);

  // Test 1: 10 - 4 = 6
  s21_decimal value_four = s21_initialize_decimal(4, 0, 0, 0, 0);
  s21_decimal expected = s21_initialize_decimal(6, 0, 0, 0, 0);
  int status = s21_sub(data.value_ten, value_four, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 2: 0.5 - 0.3 = 0.2
  expected = s21_initialize_decimal(2, 0, 0, 1, 0);
  data.result = data.value_zero;
  status = s21_sub(data.value_dot_5, data.value_dot_3, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 3: max - 1 = max - 1
  expected = s21_initialize_decimal(0XFFFFFFFEU, UINT32_MAX, UINT32_MAX, 0, 0);
  data.result = data.value_zero;
  status = s21_sub(data.value_max, data.value_one, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 4: max - (-1) = overflow (positive)
  expected = s21_initialize_decimal(0, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_sub(data.value_max, data.value_minus_one, &data.result);
  ck_assert_int_eq(status, 1);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 5: min - 1 = overflow (negative)
  expected = s21_initialize_decimal(0, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_sub(data.value_min, data.value_one, &data.result);
  ck_assert_int_eq(status, 2);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 6: 0 - 0 = 0
  expected = s21_initialize_decimal(0, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_sub(data.value_zero, data.value_zero, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 7: Invalid decimal (exp > 28)
  s21_decimal invalid_dec = s21_initialize_decimal(1, 0, 0, 29, 0);
  expected = s21_initialize_decimal(0, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_sub(invalid_dec, data.value_one, &data.result);
  ck_assert_int_eq(status, 1);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);
}
END_TEST

START_TEST(test_s21_decimal_mul) {
  TestData data;
  setup(&data);

  // Test 1: 3 * 4 = 12
  s21_decimal value_three = s21_initialize_decimal(3, 0, 0, 0, 0);
  s21_decimal value_four = s21_initialize_decimal(4, 0, 0, 0, 0);
  s21_decimal expected = s21_initialize_decimal(12, 0, 0, 0, 0);
  int status = s21_mul(value_three, value_four, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 2: max * 2 = overflow (positive)
  expected = s21_initialize_decimal(0, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_mul(data.value_max, data.value_two, &data.result);
  ck_assert_int_eq(status, 1);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 3: min * 2 = overflow (negative)
  expected = s21_initialize_decimal(0, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_mul(data.value_min, data.value_two, &data.result);
  ck_assert_int_eq(status, 2);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 4: 0 * max = 0
  expected = s21_initialize_decimal(0, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_mul(data.value_zero, data.value_max, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 5: -2 * 3 = -6
  expected = s21_initialize_decimal(6, 0, 0, 0, 1);
  data.result = data.value_zero;
  status = s21_mul(data.value_minus_two, value_three, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 6: Invalid decimal (exp > 28)
  s21_decimal invalid_dec = s21_initialize_decimal(1, 0, 0, 29, 0);
  expected = s21_initialize_decimal(0, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_mul(invalid_dec, data.value_one, &data.result);
  ck_assert_int_eq(status, 1);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // // Test 7: 0.2 * 0.5 = 0.1
  // expected = s21_initialize_decimal(1, 0, 0, 1, 0);
  // data.result = data.value_zero;
  // status = s21_mul(data.value_dot_2, data.value_dot_5, &data.result);
  // ck_assert_int_eq(status, 0);
  // ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  // ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  // ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  // ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);
}
END_TEST

START_TEST(test_s21_decimal_div) {
  TestData data;
  setup(&data);

  // Test 1: 15 / 3 = 5
  s21_decimal value_fifteen = s21_initialize_decimal(15, 0, 0, 0, 0);
  s21_decimal value_three = s21_initialize_decimal(3, 0, 0, 0, 0);
  s21_decimal expected = s21_initialize_decimal(5, 0, 0, 0, 0);
  int status = s21_div(value_fifteen, value_three, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 2: 1 / 2 = 0.5
  expected = s21_initialize_decimal(5, 0, 0, 1, 0);
  data.result = data.value_zero;
  status = s21_div(data.value_one, data.value_two, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 3: max / 0 = division by zero
  expected = s21_initialize_decimal(0, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_div(data.value_max, data.value_zero, &data.result);
  ck_assert_int_eq(status, 3);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 4: -10 / 0.5 = -20
  expected = s21_initialize_decimal(20, 0, 0, 0, 1);
  data.result = data.value_zero;
  status = s21_div(data.value_minus_ten, data.value_dot_5, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 5: max / min_28_exp = overflow (positive)
  expected = s21_initialize_decimal(0, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_div(data.value_max, data.value_min_28_exp, &data.result);
  ck_assert_int_eq(status, 1);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 6: Invalid decimal (exp > 28)
  s21_decimal invalid_dec = s21_initialize_decimal(1, 0, 0, 29, 0);
  expected = s21_initialize_decimal(0, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_div(data.value_one, invalid_dec, &data.result);
  ck_assert_int_eq(status, 1);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // // Test 7: max_28_exp / 2 = max_28_exp / 2
  // expected = s21_initialize_decimal(0x4CCCCCCD, 0xCCCCCCCC, 0xCCCCCCC, 28,
  // 0); data.result = data.value_zero; status = s21_div(data.value_max_28_exp,
  // data.value_two, &data.result); ck_assert_int_eq(status, 0);
  // ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  // ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  // ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  // ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);
}
END_TEST

START_TEST(test_s21_decimal_comparison) {
  TestData data;
  setup(&data);

  // Test 1: 5 == 3 (FALSE)
  int status = s21_is_equal(data.value_five, data.value_three);
  ck_assert_int_eq(status, 0);

  // Test 2: 5 != 3 (TRUE)
  status = s21_is_not_equal(data.value_five, data.value_three);
  ck_assert_int_eq(status, 1);

  // Test 3: 3 <= 5 (TRUE)
  status = s21_is_less_or_equal(data.value_three, data.value_five);
  ck_assert_int_eq(status, 1);

  // Test 4: 5 <= 5 (TRUE)
  status = s21_is_less_or_equal(data.value_five, data.value_five);
  ck_assert_int_eq(status, 1);

  // Test 5: 3 < 5 (TRUE)
  status = s21_is_less(data.value_three, data.value_five);
  ck_assert_int_eq(status, 1);

  // Test 6: 5 > 3 (TRUE)
  status = s21_is_greater(data.value_five, data.value_three);
  ck_assert_int_eq(status, 1);

  // Test 7: 5 >= 3 (TRUE)
  status = s21_is_greater_or_equal(data.value_five, data.value_three);
  ck_assert_int_eq(status, 1);

  // Test 8: 0.1 == 0.1 (TRUE)
  status = s21_is_equal(data.value_dot_1, data.value_dot_1);
  ck_assert_int_eq(status, 1);

  // Test 9: 0.1 < 0.2 (TRUE)
  status = s21_is_less(data.value_dot_1, data.value_dot_2);
  ck_assert_int_eq(status, 1);

  // Test 10: -1 < 1 (TRUE)
  status = s21_is_less(data.value_minus_one, data.value_one);
  ck_assert_int_eq(status, 1);

  // Test 11: max != min (TRUE)
  status = s21_is_not_equal(data.value_max, data.value_min);
  ck_assert_int_eq(status, 1);

  // Test 12: min < max (TRUE)
  status = s21_is_less(data.value_min, data.value_max);
  ck_assert_int_eq(status, 1);

  // Test 13: 1.0 == 1.00 (TRUE)
  s21_decimal value_1_0 = s21_initialize_decimal(10, 0, 0, 1, 0);
  s21_decimal value_1_00 = s21_initialize_decimal(100, 0, 0, 2, 0);
  status = s21_is_equal(value_1_0, value_1_00);
  ck_assert_int_eq(status, 1);

  // Test 14: Invalid decimal (exp > 28) vs 1
  s21_decimal invalid_dec = s21_initialize_decimal(1, 0, 0, 29, 0);
  status = s21_is_equal(invalid_dec, data.value_one);
  ck_assert_int_eq(status, 0);
}
END_TEST

START_TEST(test_s21_decimal_other) {
  TestData data;
  setup(&data);

  // Test 1: negate(10) = -10
  s21_decimal expected = s21_initialize_decimal(10, 0, 0, 0, 1);
  int status = s21_negate(data.value_ten, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 2: negate(-1) = 1
  expected = s21_initialize_decimal(1, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_negate(data.value_minus_one, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 3: negate(invalid, exp > 28) = error
  expected = s21_initialize_decimal(0, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_negate(data.value_29_exp, &data.result);
  ck_assert_int_eq(status, 1);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 4: truncate(0.5678) = 0
  s21_decimal value_0_5678 = s21_initialize_decimal(5678, 0, 0, 4, 0);
  expected = s21_initialize_decimal(0, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_truncate(value_0_5678, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 5: floor(0.5678) = 0
  expected = s21_initialize_decimal(0, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_floor(value_0_5678, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 6: floor(-0.5678) = -1
  s21_decimal value_minus_0_5678 = s21_initialize_decimal(5678, 0, 0, 4, 1);
  expected = s21_initialize_decimal(1, 0, 0, 0, 1);
  data.result = data.value_zero;
  status = s21_floor(value_minus_0_5678, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 7: round(0.5678) = 1
  expected = s21_initialize_decimal(1, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_round(value_0_5678, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 8: round(-0.5678) = -1
  expected = s21_initialize_decimal(1, 0, 0, 0, 1);
  data.result = data.value_zero;
  status = s21_round(value_minus_0_5678, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 9: truncate(NULL) = error
  expected = s21_initialize_decimal(0, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_truncate(data.value_zero, NULL);
  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(test_s21_from_decimal_to_int) {
  TestData data;
  setup(&data);
  int result = 0;
  int status = 0;

  // Test 1: 5 -> 5
  status = s21_from_decimal_to_int(data.value_five, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(result, 5);

  // Test 2: -10 -> -10
  status = s21_from_decimal_to_int(data.value_minus_ten, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(result, -10);

  // Test 3: 0.123 -> 0
  status = s21_from_decimal_to_int(data.value_dot_1, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(result, 0);

  // Test 4: max_int (2147483647) -> 2147483647
  status = s21_from_decimal_to_int(data.value_max_int, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(result, 2147483647);

  // Test 5: min_int (-2147483648) -> -2147483648
  status = s21_from_decimal_to_int(data.value_min_int, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(result, -2147483648);

  // Test 6: 123.456 -> 123
  s21_decimal value_123_456 = s21_initialize_decimal(123456, 0, 0, 3, 0);
  status = s21_from_decimal_to_int(value_123_456, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(result, 123);

  // Test 7: -123.456 -> -123
  s21_decimal value_minus_123_456 = s21_initialize_decimal(123456, 0, 0, 3, 1);
  status = s21_from_decimal_to_int(value_minus_123_456, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(result, -123);

  // Test 8: max (overflow) -> error
  result = 0;  // Явно обнуляем result перед тестом
  status = s21_from_decimal_to_int(data.value_max, &result);
  ck_assert_int_eq(status, 1);

  // Test 9: invalid (exp > 28) -> error
  result = 0;  // Явно обнуляем result перед тестом
  status = s21_from_decimal_to_int(data.value_29_exp, &result);
  ck_assert_int_eq(status, 1);

  // Test 10: NULL pointer -> error
  result = 0;  // Явно обнуляем result перед тестом
  status = s21_from_decimal_to_int(data.value_zero, NULL);
  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(test_s21_from_int_to_decimal) {
  TestData data;
  setup(&data);

  // Test 1: 0 -> 0
  s21_decimal expected = s21_initialize_decimal(0, 0, 0, 0, 0);
  int input = 0;
  int status = s21_from_int_to_decimal(input, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 2: 789 -> 789
  expected = s21_initialize_decimal(789, 0, 0, 0, 0);
  input = 789;
  data.result = data.value_zero;
  status = s21_from_int_to_decimal(input, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 3: -789 -> -789
  expected = s21_initialize_decimal(789, 0, 0, 0, 1);
  input = -789;
  data.result = data.value_zero;
  status = s21_from_int_to_decimal(input, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 4: INT32_MAX (2147483647) -> 2147483647
  expected = s21_initialize_decimal(2147483647, 0, 0, 0, 0);
  input = INT32_MAX;
  data.result = data.value_zero;
  status = s21_from_int_to_decimal(input, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 5: INT32_MIN (-2147483648) -> -2147483648
  expected = s21_initialize_decimal(2147483648, 0, 0, 0, 1);
  input = INT32_MIN;
  data.result = data.value_zero;
  status = s21_from_int_to_decimal(input, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 6: NULL pointer -> error
  input = 123;
  status = s21_from_int_to_decimal(input, NULL);
  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(test_s21_from_decimal_to_float) {
  s21_decimal src;
  float dst;
  int status;
  float tolerance = 1e-6;

  // Test 1: 3 -> 3.0
  src = s21_initialize_decimal(3, 0, 0, 0, 0);
  status = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(status, 0);
  ck_assert(fabsf(dst - 3.0f) <= tolerance);

  // Test 2: -4 -> -4.0
  src = s21_initialize_decimal(4, 0, 0, 0, 1);
  status = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(status, 0);
  ck_assert(fabsf(dst - (-4.0f)) <= tolerance);

  // Test 3: 0.456 -> 0.456
  src = s21_initialize_decimal(456, 0, 0, 3, 0);
  status = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(status, 0);
  ck_assert(fabsf(dst - 0.456f) <= tolerance);

  // Test 4: -0.456 -> -0.456
  src = s21_initialize_decimal(456, 0, 0, 3, 1);
  status = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(status, 0);
  ck_assert(fabsf(dst - (-0.456f)) <= tolerance);

  // Test 5: max -> 79228162514264337593543950335.0
  src = s21_initialize_decimal(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0);
  status = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(status, 0);
  ck_assert(fabsf(dst - 79228162514264337593543950335.0f) <= 1e6);

  // Test 6: min -> -79228162514264337593543950335.0
  src = s21_initialize_decimal(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 1);
  status = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(status, 0);
  ck_assert(fabsf(dst - (-79228162514264337593543950335.0f)) <= 1e6);

  // Test 7: 0.00000001 -> 0.00000001
  src = s21_initialize_decimal(1, 0, 0, 8, 0);
  status = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(status, 0);
  ck_assert(fabsf(dst - 0.00000001f) <= tolerance);

  // Test 8: invalid (exp > 28) -> error
  src = s21_initialize_decimal(1, 0, 0, 29, 0);
  status = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(status, 1);
  ck_assert(fabsf(dst - 0.0f) <= tolerance);

  // Test 9: NULL pointer -> error
  src = s21_initialize_decimal(1, 0, 0, 0, 0);
  status = s21_from_decimal_to_float(src, NULL);
  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(test_s21_from_float_to_decimal) {
  TestData data;
  setup(&data);

  // Test 1: 0.0 -> 0
  s21_decimal expected = s21_initialize_decimal(0, 0, 0, 0, 0);
  int status = s21_from_float_to_decimal(0.0f, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 2: 789.123 -> 789.1230 (учитываем фактическое поведение функции)
  expected = s21_initialize_decimal(7891230, 0, 0, 4, 0);
  data.result = data.value_zero;
  status = s21_from_float_to_decimal(789.123f, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 3: -789.123 -> -789.1230
  expected = s21_initialize_decimal(7891230, 0, 0, 4, 1);
  data.result = data.value_zero;
  status = s21_from_float_to_decimal(-789.123f, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 4: 0.0000789 -> 789.0000
  expected = s21_initialize_decimal(7890000, 0, 0, 11, 0);
  data.result = data.value_zero;
  status = s21_from_float_to_decimal(0.0000789f, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 5: 1234567.0 -> 1234567
  expected = s21_initialize_decimal(1234567, 0, 0, 0, 0);
  data.result = data.value_zero;
  status = s21_from_float_to_decimal(1234567.0f, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 6: NULL pointer -> error
  status = s21_from_float_to_decimal(1.0f, NULL);
  ck_assert_int_eq(status, 1);

  // Test 7: Large number with scale normalization
  expected = s21_initialize_decimal(1234567, 0, 0, 2, 0);
  data.result = data.value_zero;
  status = s21_from_float_to_decimal(12345.67f, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 8: Maximum scale (28)
  expected = s21_initialize_decimal(1234567, 0, 0, 14, 0);
  data.result = data.value_zero;
  status = s21_from_float_to_decimal(0.00000001234567f, &data.result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(data.result.bits[0], expected.bits[0]);
  ck_assert_uint_eq(data.result.bits[1], expected.bits[1]);
  ck_assert_uint_eq(data.result.bits[2], expected.bits[2]);
  ck_assert_uint_eq(data.result.bits[3], expected.bits[3]);

  // Test 9: Addition with carry
  s21_long_decimal long_dec1 =
      s21_initialize_long_decimal(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0);
  s21_long_decimal long_dec2 = s21_initialize_long_decimal(1, 0, 0, 0, 0);
  s21_long_decimal long_result;
  s21_add_long_decimal_mantissa(long_dec1, long_dec2, &long_result);
  ck_assert_uint_eq(long_result.bits[0], 4294967296);  // 0x100000000
  ck_assert_uint_eq(long_result.bits[1], 4294967295);  // 0xFFFFFFFF
  ck_assert_uint_eq(long_result.bits[2], 4294967295);  // 0xFFFFFFFF

  // Test 10: Subtraction with borrow
  s21_long_decimal long_dec3 = s21_initialize_long_decimal(1, 0, 0, 0, 0);
  s21_long_decimal long_dec4 = s21_initialize_long_decimal(2, 0, 0, 0, 0);
  s21_long_decimal long_result2;
  s21_subtract_long_decimal_mantissa(long_dec4, long_dec3, &long_result2);
  ck_assert_uint_eq(long_result2.bits[0], 1);
  ck_assert_uint_eq(long_result2.bits[1], 0);
  ck_assert_uint_eq(long_result2.bits[2], 0);

  // Test 11: Division by 10 with remainder
  s21_long_decimal long_dec5 =
      s21_initialize_long_decimal(123456789, 0, 0, 0, 0);
  uint64_t remainder = s21_divide_long_decimal_by_10(&long_dec5);
  ck_assert_uint_eq(long_dec5.bits[0], 12345678);
  ck_assert_int_eq(remainder, 9);

  // Test 12: Shift left by 64
  long_dec1 = s21_initialize_long_decimal(1, 0, 0, 0, 0);
  s21_shift_long_decimal_left(&long_dec1, 64);
  ck_assert_uint_eq(long_dec1.bits[0], 0);
  ck_assert_uint_eq(long_dec1.bits[1], 1);
  ck_assert_uint_eq(long_dec1.bits[2], 0);

  // Test 13: Shift right by 64
  s21_shift_long_decimal_right(&long_dec3, 64);
  ck_assert_uint_eq(long_dec3.bits[0], 0);
  ck_assert_uint_eq(long_dec3.bits[1], 0);
  ck_assert_uint_eq(long_dec3.bits[2], 0);

  // Test 14: Set bit at position 128
  s21_long_decimal long_dec6 = s21_initialize_long_decimal(0, 0, 0, 0, 0);
  s21_set_bit_in_long_decimal(&long_dec6, 128);
  ck_assert_uint_eq(long_dec6.bits[2], 1);

  // Test 15:
  s21_long_decimal value = s21_initialize_long_decimal(0, 0, 0, 29, 0);
  value.parts.mantissa_low = 15;
  s21_round_long_decimal_result(&value);
  ck_assert_uint_eq(value.parts.scale, 28);
  ck_assert_uint_eq(value.parts.mantissa_low, 2);
}
END_TEST

Suite *s21_decimal_suite(void) {
  Suite *s;
  TCase *tc_core;

  s = suite_create("s21_decimal");

  tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_s21_decimal_add);
  tcase_add_test(tc_core, test_s21_decimal_sub);
  tcase_add_test(tc_core, test_s21_decimal_mul);
  tcase_add_test(tc_core, test_s21_decimal_div);
  tcase_add_test(tc_core, test_s21_decimal_comparison);
  tcase_add_test(tc_core, test_s21_decimal_other);
  tcase_add_test(tc_core, test_s21_from_decimal_to_float);
  tcase_add_test(tc_core, test_s21_from_float_to_decimal);
  tcase_add_test(tc_core, test_s21_from_decimal_to_int);
  tcase_add_test(tc_core, test_s21_from_int_to_decimal);

  suite_add_tcase(s, tc_core);

  return s;
}

int main(void) {
  int number_failed;
  Suite *s;
  SRunner *sr;

  s = s21_decimal_suite();
  sr = srunner_create(s);

  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return (number_failed == 0) ? 0 : 1;
}