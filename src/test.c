#include <check.h>
#include <math.h>

#include "s21_matrix.h"

#define EPS 1e-7

START_TEST(test_create_matrix_success) {
  s21_matrix A;
  int res = s21_create_matrix(3, 3, &A);
  ck_assert_int_eq(res, S21_OK);
  ck_assert_int_eq(A.rows, 3);
  ck_assert_int_eq(A.columns, 3);
  ck_assert_ptr_nonnull(A.matrix);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_create_matrix_invalid) {
  s21_matrix A;
  ck_assert_int_eq(s21_create_matrix(0, 3, &A), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_create_matrix(3, -1, &A), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_create_matrix(-5, -5, &A), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_create_matrix(3, 3, NULL), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_create_matrix(0, 0, &A), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_create_matrix(0, 5, &A), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_create_matrix(5, 0, &A), S21_ERROR_MATRIX);
}
END_TEST

START_TEST(test_remove_matrix_success) {
  s21_matrix A;
  s21_create_matrix(3, 3, &A);
  s21_remove_matrix(&A);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
  ck_assert_ptr_null(A.matrix);
}
END_TEST

START_TEST(test_remove_matrix_null) { s21_remove_matrix(NULL); }
END_TEST

START_TEST(test_eq_matrix_success) {
  s21_matrix A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;
  B.matrix[0][0] = 1.0;
  B.matrix[0][1] = 2.0;
  B.matrix[1][0] = 3.0;
  B.matrix[1][1] = 4.0;
  ck_assert_int_eq(s21_eq_matrix(&A, &B), SUCCESS);
  B.matrix[1][1] = 4.0 + 1e-8;
  ck_assert_int_eq(s21_eq_matrix(&A, &B), SUCCESS);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_fail) {
  s21_matrix A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 3, &B);
  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_errors) {
  s21_matrix A, B, C = {NULL, 0, 0};
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  ck_assert_int_eq(s21_eq_matrix(NULL, &B), FAILURE);
  ck_assert_int_eq(s21_eq_matrix(&A, NULL), FAILURE);
  ck_assert_int_eq(s21_eq_matrix(&C, &B), FAILURE);
  ck_assert_int_eq(s21_eq_matrix(&A, &C), FAILURE);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_different_values) {
  s21_matrix A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  A.matrix[0][0] = 1.0;
  B.matrix[0][0] = 2.0;
  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_sum_matrix_success) {
  s21_matrix A, B, R;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;
  B.matrix[0][0] = 2.0;
  B.matrix[0][1] = 3.0;
  B.matrix[1][0] = 4.0;
  B.matrix[1][1] = 5.0;
  ck_assert_int_eq(s21_sum_matrix(&A, &B, &R), S21_OK);
  ck_assert_double_eq_tol(R.matrix[0][0], 3.0, EPS);
  ck_assert_double_eq_tol(R.matrix[1][1], 9.0, EPS);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_sum_matrix_invalid) {
  s21_matrix A, B, R;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(3, 3, &B);
  ck_assert_int_eq(s21_sum_matrix(&A, &B, &R), S21_ERROR_CALC);
  ck_assert_int_eq(s21_sum_matrix(NULL, &B, &R), S21_ERROR_MATRIX);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_sum_matrix_errors) {
  s21_matrix A, B, R, C = {NULL, 0, 0};
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  ck_assert_int_eq(s21_sum_matrix(NULL, &B, &R), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_sum_matrix(&A, NULL, &R), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_sum_matrix(&A, &B, NULL), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_sum_matrix(&C, &B, &R), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_sum_matrix(&A, &C, &R), S21_ERROR_MATRIX);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_sub_matrix_success) {
  s21_matrix A, B, R;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  A.matrix[0][0] = 5.0;
  A.matrix[1][1] = 11.0;
  B.matrix[0][0] = 2.0;
  B.matrix[1][1] = 5.0;
  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_OK);
  ck_assert_double_eq_tol(R.matrix[0][0], 3.0, EPS);
  ck_assert_double_eq_tol(R.matrix[1][1], 6.0, EPS);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_sub_matrix_invalid) {
  s21_matrix A, B, R;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(3, 3, &B);
  ck_assert_int_eq(s21_sub_matrix(&A, &B, &R), S21_ERROR_CALC);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_sub_matrix_errors) {
  s21_matrix A, B, R, C = {NULL, 0, 0};
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  ck_assert_int_eq(s21_sub_matrix(NULL, &B, &R), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_sub_matrix(&A, NULL, &R), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_sub_matrix(&A, &B, NULL), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_sub_matrix(&C, &B, &R), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_sub_matrix(&A, &C, &R), S21_ERROR_MATRIX);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_mult_number_success) {
  s21_matrix A, R;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;
  ck_assert_int_eq(s21_mult_number(&A, 2.0, &R), S21_OK);
  ck_assert_double_eq_tol(R.matrix[0][0], 2.0, EPS);
  ck_assert_double_eq_tol(R.matrix[0][1], 4.0, EPS);
  ck_assert_double_eq_tol(R.matrix[1][0], 6.0, EPS);
  ck_assert_double_eq_tol(R.matrix[1][1], 8.0, EPS);
  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_mult_number_zero) {
  s21_matrix A, R;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 10.0;
  A.matrix[1][1] = -5.0;
  ck_assert_int_eq(s21_mult_number(&A, 0.0, &R), S21_OK);
  ck_assert_double_eq_tol(R.matrix[0][0], 0.0, EPS);
  ck_assert_double_eq_tol(R.matrix[1][1], 0.0, EPS);
  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_mult_number_errors) {
  s21_matrix A, R, C = {NULL, 0, 0};
  s21_create_matrix(2, 2, &A);
  ck_assert_int_eq(s21_mult_number(NULL, 2.0, &R), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_mult_number(&A, 2.0, NULL), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_mult_number(&C, 2.0, &R), S21_ERROR_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_mult_matrix_success) {
  s21_matrix A, B, R;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(3, 2, &B);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 6;
  B.matrix[0][0] = 7;
  B.matrix[0][1] = 8;
  B.matrix[1][0] = 9;
  B.matrix[1][1] = 10;
  B.matrix[2][0] = 11;
  B.matrix[2][1] = 12;
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &R), S21_OK);
  ck_assert_double_eq_tol(R.matrix[0][0], 58.0, EPS);
  ck_assert_double_eq_tol(R.matrix[1][1], 154.0, EPS);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_mult_matrix_invalid_size) {
  s21_matrix A, B, R;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(3, 3, &B);
  ck_assert_int_eq(s21_mult_matrix(&A, &B, &R), S21_ERROR_CALC);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_mult_matrix_errors) {
  s21_matrix A, B, R, C = {NULL, 0, 0};
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  ck_assert_int_eq(s21_mult_matrix(NULL, &B, &R), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_mult_matrix(&A, NULL, &R), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_mult_matrix(&A, &B, NULL), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_mult_matrix(&C, &B, &R), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_mult_matrix(&A, &C, &R), S21_ERROR_MATRIX);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_transpose_success) {
  s21_matrix A, R;
  s21_create_matrix(2, 3, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 6;
  ck_assert_int_eq(s21_transpose(&A, &R), S21_OK);
  ck_assert_int_eq(R.rows, 3);
  ck_assert_int_eq(R.columns, 2);
  ck_assert_double_eq_tol(R.matrix[0][1], 4.0, EPS);
  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_transpose_errors) {
  s21_matrix A, R, C = {NULL, 0, 0};
  s21_create_matrix(2, 2, &A);
  ck_assert_int_eq(s21_transpose(NULL, &R), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_transpose(&A, NULL), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_transpose(&C, &R), S21_ERROR_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_3x3) {
  s21_matrix A;
  double det;
  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 0;
  A.matrix[1][1] = 4;
  A.matrix[1][2] = 2;
  A.matrix[2][0] = 5;
  A.matrix[2][1] = 2;
  A.matrix[2][2] = 1;
  ck_assert_int_eq(s21_determinant(&A, &det), S21_OK);
  ck_assert_double_eq_tol(det, -40.0, EPS);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_invalid) {
  s21_matrix A;
  double det;
  s21_create_matrix(2, 3, &A);
  ck_assert_int_eq(s21_determinant(&A, &det), S21_ERROR_CALC);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_errors) {
  s21_matrix A, C = {NULL, 0, 0};
  double det;
  s21_create_matrix(2, 2, &A);
  ck_assert_int_eq(s21_determinant(NULL, &det), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_determinant(&A, NULL), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_determinant(&C, &det), S21_ERROR_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_1x1) {
  s21_matrix A;
  double det;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 7.5;
  ck_assert_int_eq(s21_determinant(&A, &det), S21_OK);
  ck_assert_double_eq_tol(det, 7.5, EPS);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_2x2) {
  s21_matrix A;
  double det;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;
  ck_assert_int_eq(s21_determinant(&A, &det), S21_OK);
  ck_assert_double_eq_tol(det, -2.0, EPS);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_calc_complements_success) {
  s21_matrix A, R;
  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 0;
  A.matrix[1][1] = 4;
  A.matrix[1][2] = 2;
  A.matrix[2][0] = 5;
  A.matrix[2][1] = 2;
  A.matrix[2][2] = 1;
  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_OK);
  ck_assert_double_eq_tol(R.matrix[0][0], 0.0, EPS);
  ck_assert_double_eq_tol(R.matrix[0][1], 10.0, EPS);
  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_calc_complements_errors) {
  s21_matrix A, R, C = {NULL, 0, 0};
  s21_create_matrix(2, 2, &A);
  ck_assert_int_eq(s21_calc_complements(NULL, &R), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_calc_complements(&A, NULL), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_calc_complements(&C, &R), S21_ERROR_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_calc_complements_1x1) {
  s21_matrix A, R;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 10.0;
  ck_assert_int_eq(s21_calc_complements(&A, &R), S21_OK);
  ck_assert_double_eq_tol(R.matrix[0][0], 1.0, EPS);
  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_inverse_matrix_success) {
  s21_matrix A, R;
  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 2;
  A.matrix[0][1] = 5;
  A.matrix[0][2] = 7;
  A.matrix[1][0] = 6;
  A.matrix[1][1] = 3;
  A.matrix[1][2] = 4;
  A.matrix[2][0] = 5;
  A.matrix[2][1] = -2;
  A.matrix[2][2] = -3;
  ck_assert_int_eq(s21_inverse_matrix(&A, &R), S21_OK);
  ck_assert_double_eq_tol(R.matrix[0][0], 1.0, EPS);
  ck_assert_double_eq_tol(R.matrix[1][0], -38.0, EPS);
  ck_assert_double_eq_tol(R.matrix[2][2], 24.0, EPS);
  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_inverse_matrix_1x1) {
  s21_matrix A, R;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 5.0;
  ck_assert_int_eq(s21_inverse_matrix(&A, &R), S21_OK);
  ck_assert_double_eq_tol(R.matrix[0][0], 0.2, EPS);
  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_inverse_matrix_invalid) {
  s21_matrix A, R;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 4;
  ck_assert_int_eq(s21_inverse_matrix(&A, &R), S21_ERROR_CALC);
  s21_remove_matrix(&A);
  s21_create_matrix(2, 3, &A);
  ck_assert_int_eq(s21_inverse_matrix(&A, &R), S21_ERROR_CALC);
  ck_assert_int_eq(s21_inverse_matrix(NULL, &R), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_inverse_matrix(&A, NULL), S21_ERROR_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_matrix_2x2) {
  s21_matrix A, R;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 4;
  A.matrix[0][1] = 7;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 6;
  ck_assert_int_eq(s21_inverse_matrix(&A, &R), S21_OK);
  ck_assert_double_eq_tol(R.matrix[0][0], 0.6, EPS);
  ck_assert_double_eq_tol(R.matrix[0][1], -0.7, EPS);
  ck_assert_double_eq_tol(R.matrix[1][0], -0.2, EPS);
  ck_assert_double_eq_tol(R.matrix[1][1], 0.4, EPS);
  s21_remove_matrix(&A);
  s21_remove_matrix(&R);
}
END_TEST

START_TEST(test_inverse_matrix_near_zero_determinant) {
  s21_matrix A, R;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 1.0;
  A.matrix[1][0] = 1.0;
  A.matrix[1][1] = 1.0 + 1e-9;
  ck_assert_int_eq(s21_inverse_matrix(&A, &R), S21_ERROR_CALC);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_matrix_errors_null) {
  s21_matrix A, R, C = {NULL, 0, 0};
  s21_create_matrix(2, 2, &A);
  ck_assert_int_eq(s21_inverse_matrix(NULL, &R), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_inverse_matrix(&A, NULL), S21_ERROR_MATRIX);
  ck_assert_int_eq(s21_inverse_matrix(&C, &R), S21_ERROR_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

Suite *matrix_suite(void) {
  Suite *s = suite_create("s21_matrix");

  TCase *tc_create = tcase_create("create_remove");
  tcase_add_test(tc_create, test_create_matrix_success);
  tcase_add_test(tc_create, test_create_matrix_invalid);
  tcase_add_test(tc_create, test_remove_matrix_success);
  tcase_add_test(tc_create, test_remove_matrix_null);
  suite_add_tcase(s, tc_create);

  TCase *tc_eq = tcase_create("eq");
  tcase_add_test(tc_eq, test_eq_matrix_success);
  tcase_add_test(tc_eq, test_eq_matrix_fail);
  tcase_add_test(tc_eq, test_eq_matrix_errors);
  tcase_add_test(tc_eq, test_eq_matrix_different_values);
  suite_add_tcase(s, tc_eq);

  TCase *tc_sum = tcase_create("sum");
  tcase_add_test(tc_sum, test_sum_matrix_success);
  tcase_add_test(tc_sum, test_sum_matrix_invalid);
  tcase_add_test(tc_sum, test_sum_matrix_errors);
  suite_add_tcase(s, tc_sum);

  TCase *tc_sub = tcase_create("sub");
  tcase_add_test(tc_sub, test_sub_matrix_success);
  tcase_add_test(tc_sub, test_sub_matrix_invalid);
  tcase_add_test(tc_sub, test_sub_matrix_errors);
  suite_add_tcase(s, tc_sub);

  TCase *tc_mult_number = tcase_create("mult_number");
  tcase_add_test(tc_mult_number, test_mult_number_success);
  tcase_add_test(tc_mult_number, test_mult_number_zero);
  tcase_add_test(tc_mult_number, test_mult_number_errors);
  suite_add_tcase(s, tc_mult_number);

  TCase *tc_mult = tcase_create("mult_matrix");
  tcase_add_test(tc_mult, test_mult_matrix_success);
  tcase_add_test(tc_mult, test_mult_matrix_invalid_size);
  tcase_add_test(tc_mult, test_mult_matrix_errors);
  suite_add_tcase(s, tc_mult);

  TCase *tc_transpose = tcase_create("transpose");
  tcase_add_test(tc_transpose, test_transpose_success);
  tcase_add_test(tc_transpose, test_transpose_errors);
  suite_add_tcase(s, tc_transpose);

  TCase *tc_det = tcase_create("determinant");
  tcase_add_test(tc_det, test_determinant_3x3);
  tcase_add_test(tc_det, test_determinant_invalid);
  tcase_add_test(tc_det, test_determinant_errors);
  tcase_add_test(tc_det, test_determinant_1x1);
  tcase_add_test(tc_det, test_determinant_2x2);
  suite_add_tcase(s, tc_det);

  TCase *tc_comp = tcase_create("complements");
  tcase_add_test(tc_comp, test_calc_complements_success);
  tcase_add_test(tc_comp, test_calc_complements_errors);
  tcase_add_test(tc_comp, test_calc_complements_1x1);
  suite_add_tcase(s, tc_comp);

  TCase *tc_inv = tcase_create("inverse");
  tcase_add_test(tc_inv, test_inverse_matrix_success);
  tcase_add_test(tc_inv, test_inverse_matrix_1x1);
  tcase_add_test(tc_inv, test_inverse_matrix_invalid);
  tcase_add_test(tc_inv, test_inverse_matrix_2x2);
  tcase_add_test(tc_inv, test_inverse_matrix_near_zero_determinant);
  tcase_add_test(tc_inv, test_inverse_matrix_errors_null);
  suite_add_tcase(s, tc_inv);

  return s;
}

int main(void) {
  int number_failed;
  Suite *s = matrix_suite();
  SRunner *sr = srunner_create(s);
  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return (number_failed == 0) ? 0 : 1;
}