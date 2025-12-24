#include "s21_matrix.h"

int matrix_true(matrix_t *matrix) {
  int res;
  if (matrix != NULL && matrix->matrix != NULL && matrix->rows >= 1 &&
      matrix->columns >= 1) {
    res = 1;
  } else {
    res = 0;
  }
  return res;
}

int matrix_minor(int row, int column, matrix_t *A, matrix_t *result) {
  int e = 1;
  if (A->matrix != NULL) {
    e = s21_create_matrix(A->rows - 1, A->columns - 1, result);
    if (e == 0) {
      int m, n;
      for (int i = 0; i < A->rows; i++) {
        m = i;
        if (i > row - 1) m--;
        for (int j = 0; j < A->columns; j++) {
          n = j;
          if (j > column - 1) n--;
          if (i != row - 1 && j != column - 1) {
            result->matrix[m][n] = A->matrix[i][j];
          }
        }
      }
    }
  }
  return e;
}

double matrix_determinant_recursive(matrix_t *A) {
  double result = 0;
  if (A->rows == 2) {
    result =
        A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
  } else {
    for (int i = 0; i < A->rows; i++) {
      matrix_t minor;
      matrix_minor(1, i + 1, A, &minor);
      result +=
          pow(-1, i) * A->matrix[0][i] * matrix_determinant_recursive(&minor);
      s21_remove_matrix(&minor);
    }
  }
  return result;
}

int matrix_calc_helper(matrix_t *A, matrix_t *result) {
  int e = 0;
  result->matrix[0][0] = 1;
  if (A->rows != 1) {
    for (int i = 0; i < A->rows && !e; i++) {
      for (int j = 0; j < A->columns && !e; j++) {
        matrix_t minored;
        double deted;
        e = matrix_minor(i + 1, j + 1, A, &minored);
        if (e == 0) {
          e = s21_determinant(&minored, &deted);
          if (e == 0) {
            result->matrix[i][j] = pow(-1, i + j) * deted;
          }
        }
        s21_remove_matrix(&minored);
      }
    }
  }
  return e;
}

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  int e = 0;
  if (rows < 1 || columns < 1) {
    e = 1;
  } else {
    result->rows = rows;
    result->columns = columns;
    result->matrix = calloc(rows, sizeof(double *));
    e = 1;
    if (result->matrix != NULL) {
      for (int i = 0; i < result->rows; i++) {
        result->matrix[i] = calloc(columns, sizeof(double));
      }
      e = 0;
    }
  }
  return e;
}

void s21_remove_matrix(matrix_t *A) {
  if (A->matrix) {
    for (int i = 0; i < A->rows; i++) {
      if (A->matrix[i]) free(A->matrix[i]);
    }
    free(A->matrix);
    A->matrix = NULL;
  }
  A->rows = 0;
  A->columns = 0;
}

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  int e = 0;
  if (matrix_true(A) && matrix_true(B)) {
    if (A->rows == B->rows && A->columns == B->columns) {
      e = 1;
      for (int i = 0; i < A->rows && e; i++) {
        for (int j = 0; j < A->columns && e; j++) {
          if (fabs(A->matrix[i][j] - B->matrix[i][j]) > 1e-6) {
            e = 0;
          }
        }
      }
    }
  }
  return e;
}

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int e = 1;
  if (matrix_true(A) && matrix_true(B)) {
    e = 2;
    if (A->rows == B->rows && A->columns == B->columns) {
      e = s21_create_matrix(A->rows, A->columns, result);
      if (e == 0) {
        for (int i = 0; i < A->rows; i++) {
          for (int j = 0; j < A->columns; j++) {
            result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
          }
        }
      }
    }
  }
  return e;
}

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int e = 1;
  if (matrix_true(A) && matrix_true(B)) {
    e = 2;
    if (A->rows == B->rows && A->columns == B->columns) {
      e = s21_create_matrix(A->rows, A->columns, result);
      if (e == 0) {
        for (int i = 0; i < A->rows; i++) {
          for (int j = 0; j < A->columns; j++) {
            result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
          }
        }
      }
    }
  }
  return e;
}

int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  int e = 1;
  if (matrix_true(A)) {
    e = s21_create_matrix(A->rows, A->columns, result);
    if (e == 0) {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[i][j] = A->matrix[i][j] * number;
        }
      }
    }
  }
  return e;
}

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int e = 1;
  if (matrix_true(A) && matrix_true(B)) {
    if (A->columns == B->rows) {
      e = s21_create_matrix(A->rows, B->columns, result);
      if (e == 0) {
        for (int i = 0; i < A->rows; i++) {
          for (int j = 0; j < B->columns; j++) {
            for (int k = 0; k < B->rows; k++) {
              result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
            }
          }
        }
      }
    } else {
      e = 2;
    }
  }
  return e;
}

int s21_transpose(matrix_t *A, matrix_t *result) {
  int e = 1;
  if (A->columns && A->rows) {
    e = s21_create_matrix(A->columns, A->rows, result);
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        result->matrix[j][i] = A->matrix[i][j];
      }
    }
  }
  return e;
}

int s21_determinant(matrix_t *A, double *result) {
  int e = 1;
  if (matrix_true(A)) {
    e = 2;
    if (A->rows == A->columns) {
      e = 0;
      *result = A->matrix[0][0];
      if (A->rows != 1) {
        *result = matrix_determinant_recursive(A);
      }
    }
  }
  return e;
}

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  int e = 1;
  if (matrix_true(A)) {
    e = 2;
    if (A->rows == A->columns) {
      e = s21_create_matrix(A->rows, A->columns, result);
      if (e == 0) {
        e = matrix_calc_helper(A, result);
      }
    }
  }
  return e;
}

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  int e = 1;
  if (matrix_true(A)) {
    e = 2;
    double det;
    if (s21_determinant(A, &det) == 0 && fabs(det) > 1e-6) {
      matrix_t tmp_calc;
      e = s21_calc_complements(A, &tmp_calc);
      if (e == 0) {
        matrix_t tmp_trans;
        e = s21_transpose(&tmp_calc, &tmp_trans);
        if (e == 0) {
          e = s21_mult_number(&tmp_trans, 1.0 / det, result);
          s21_remove_matrix(&tmp_trans);
        }
        s21_remove_matrix(&tmp_calc);
      }
    }
  }
  return e;
}