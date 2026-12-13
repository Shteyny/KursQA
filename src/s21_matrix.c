#include "s21_matrix.h"

void s21_remove_matrix(s21_matrix *A) {
  if (A != NULL) {
    if (A->matrix != NULL) {
      for (int i = 0; i < A->rows; i++) {
        if (A->matrix[i] != NULL) {
          free(A->matrix[i]);
        }
      }
      free(A->matrix);
    }
    A->matrix = NULL;
    A->rows = 0;
    A->columns = 0;
  }
}

int s21_create_matrix(int rows, int columns, s21_matrix *result) {
  if (rows < 1 || columns < 1 || result == NULL) {
    return S21_ERROR_MATRIX;
  }

  result->matrix = (double **)calloc(rows, sizeof(double *));
  if (result->matrix == NULL) {
    return S21_ERROR_MATRIX;
  }

  result->rows = rows;
  result->columns = columns;

  for (int i = 0; i < rows; i++) {
    result->matrix[i] = (double *)calloc(columns, sizeof(double));
    if (result->matrix[i] == NULL) {
      s21_remove_matrix(result);
      return S21_ERROR_MATRIX;
    }
  }

  return S21_OK;
}

int s21_eq_matrix(s21_matrix *A, s21_matrix *B) {
  if (A == NULL || B == NULL || A->matrix == NULL || B->matrix == NULL) {
    return FAILURE;
  }
  if (A->rows != B->rows || A->columns != B->columns) {
    return FAILURE;
  }

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      if (fabs(A->matrix[i][j] - B->matrix[i][j]) > EPS) {
        return FAILURE;
      }
    }
  }
  return SUCCESS;
}

int s21_sum_matrix(s21_matrix *A, s21_matrix *B, s21_matrix *result) {
  if (A == NULL || B == NULL || result == NULL || A->matrix == NULL ||
      B->matrix == NULL) {
    return S21_ERROR_MATRIX;
  }
  if (A->rows != B->rows || A->columns != B->columns) {
    return S21_ERROR_CALC;
  }
  if (s21_create_matrix(A->rows, A->columns, result) != S21_OK) {
    return S21_ERROR_MATRIX;
  }

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
    }
  }
  return S21_OK;
}

int s21_sub_matrix(s21_matrix *A, s21_matrix *B, s21_matrix *result) {
  if (A == NULL || B == NULL || result == NULL || A->matrix == NULL ||
      B->matrix == NULL) {
    return S21_ERROR_MATRIX;
  }
  if (A->rows != B->rows || A->columns != B->columns) {
    return S21_ERROR_CALC;
  }
  if (s21_create_matrix(A->rows, A->columns, result) != S21_OK) {
    return S21_ERROR_MATRIX;
  }

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
    }
  }
  return S21_OK;
}

int s21_mult_number(s21_matrix *A, double number, s21_matrix *result) {
  if (A == NULL || result == NULL || A->matrix == NULL) {
    return S21_ERROR_MATRIX;
  }
  if (s21_create_matrix(A->rows, A->columns, result) != S21_OK) {
    return S21_ERROR_MATRIX;
  }

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] * number;
    }
  }
  return S21_OK;
}

int s21_mult_matrix(s21_matrix *A, s21_matrix *B, s21_matrix *result) {
  if (A == NULL || B == NULL || result == NULL || A->matrix == NULL ||
      B->matrix == NULL) {
    return S21_ERROR_MATRIX;
  }
  if (A->columns != B->rows) {
    return S21_ERROR_CALC;
  }
  if (s21_create_matrix(A->rows, B->columns, result) != S21_OK) {
    return S21_ERROR_MATRIX;
  }

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < B->columns; j++) {
      result->matrix[i][j] = 0;
      for (int k = 0; k < A->columns; k++) {
        result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
      }
    }
  }
  return S21_OK;
}

int s21_transpose(s21_matrix *A, s21_matrix *result) {
  if (A == NULL || result == NULL || A->matrix == NULL) {
    return S21_ERROR_MATRIX;
  }
  if (s21_create_matrix(A->columns, A->rows, result) != S21_OK) {
    return S21_ERROR_MATRIX;
  }

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[j][i] = A->matrix[i][j];
    }
  }
  return S21_OK;
}

static int s21_create_minor(s21_matrix *A, int row, int col,
                            s21_matrix *result) {
  if (s21_create_matrix(A->rows - 1, A->columns - 1, result) != S21_OK) {
    return S21_ERROR_MATRIX;
  }

  int ri = 0;
  for (int i = 0; i < A->rows; i++) {
    if (i == row) continue;

    int ci = 0;
    for (int j = 0; j < A->columns; j++) {
      if (j == col) continue;

      result->matrix[ri][ci] = A->matrix[i][j];
      ci++;
    }
    ri++;
  }
  return S21_OK;
}

int s21_determinant(s21_matrix *A, double *result) {
  if (A == NULL || result == NULL || A->matrix == NULL) {
    return S21_ERROR_MATRIX;
  }
  if (A->rows != A->columns) {
    return S21_ERROR_CALC;
  }
  if (A->rows == 1) {
    *result = A->matrix[0][0];
    return S21_OK;
  }
  if (A->rows == 2) {
    *result =
        A->matrix[0][0] * A->matrix[1][1] - A->matrix[1][0] * A->matrix[0][1];
    return S21_OK;
  }

  double det = 0;
  for (int j = 0; j < A->columns; j++) {
    s21_matrix minor;
    if (s21_create_minor(A, 0, j, &minor) != S21_OK) {
      return S21_ERROR_MATRIX;
    }

    double minor_det;
    s21_determinant(&minor, &minor_det);

    int sign = (j % 2 == 0) ? 1 : -1;
    det += sign * A->matrix[0][j] * minor_det;

    s21_remove_matrix(&minor);
  }

  *result = det;
  return S21_OK;
}

int s21_calc_complements(s21_matrix *A, s21_matrix *result) {
  if (A == NULL || result == NULL || A->matrix == NULL) {
    return S21_ERROR_MATRIX;
  }
  if (A->rows != A->columns) {
    return S21_ERROR_CALC;
  }
  if (A->rows == 1) {
    if (s21_create_matrix(1, 1, result) != S21_OK) {
      return S21_ERROR_MATRIX;
    }
    result->matrix[0][0] = 1.0;
    return S21_OK;
  }

  if (s21_create_matrix(A->rows, A->columns, result) != S21_OK) {
    return S21_ERROR_MATRIX;
  }

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      s21_matrix minor;
      if (s21_create_minor(A, i, j, &minor) != S21_OK) {
        s21_remove_matrix(result);
        return S21_ERROR_MATRIX;
      }

      double minor_det;
      s21_determinant(&minor, &minor_det);

      int sign = ((i + j) % 2 == 0) ? 1 : -1;
      result->matrix[i][j] = sign * minor_det;

      s21_remove_matrix(&minor);
    }
  }
  return S21_OK;
}

int s21_inverse_matrix(s21_matrix *A, s21_matrix *result) {
  if (A == NULL || result == NULL || A->matrix == NULL) {
    return S21_ERROR_MATRIX;
  }
  if (A->rows != A->columns) {
    return S21_ERROR_CALC;
  }

  double det;
  if (s21_determinant(A, &det) != S21_OK) {
    return S21_ERROR_CALC;
  }

  if (fabs(det) < EPS) {
    return S21_ERROR_CALC;
  }

  if (A->rows == 1) {
    if (s21_create_matrix(1, 1, result) != S21_OK) {
      return S21_ERROR_MATRIX;
    }
    result->matrix[0][0] = 1.0 / det;
    return S21_OK;
  }

  s21_matrix complements;
  if (s21_calc_complements(A, &complements) != S21_OK) {
    return S21_ERROR_MATRIX;
  }

  s21_matrix transposed;
  if (s21_transpose(&complements, &transposed) != S21_OK) {
    s21_remove_matrix(&complements);
    return S21_ERROR_MATRIX;
  }

  if (s21_mult_number(&transposed, 1.0 / det, result) != S21_OK) {
    s21_remove_matrix(&complements);
    s21_remove_matrix(&transposed);
    return S21_ERROR_MATRIX;
  }

  s21_remove_matrix(&complements);
  s21_remove_matrix(&transposed);

  return S21_OK;
}