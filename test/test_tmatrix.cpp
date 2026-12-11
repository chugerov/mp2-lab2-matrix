#include "tmatrix.h"
#include <gtest/gtest.h>

TEST(TDynamicMatrix, can_create_matrix_with_positive_length) {
  ASSERT_NO_THROW(TDynamicMatrix<int> m(5));
}

TEST(TDynamicMatrix, cant_create_too_large_matrix) {
  ASSERT_ANY_THROW(TDynamicMatrix<int> m(MAX_MATRIX_SIZE + 1));
}

TEST(TDynamicMatrix, throws_when_create_matrix_with_negative_length) {
  ASSERT_ANY_THROW(TDynamicMatrix<int> m(-5));
}

TEST(TDynamicMatrix, can_create_copied_matrix) {
  TDynamicMatrix<int> m(5);
  ASSERT_NO_THROW(TDynamicMatrix<int> m1(m));
}

TEST(TDynamicMatrix, copied_matrix_is_equal_to_source_one) {
  TDynamicMatrix<int> m(3);
  m[0][0] = 1; m[0][1] = 2; m[0][2] = 3;
  m[1][0] = 4; m[1][1] = 5; m[1][2] = 6;
  m[2][0] = 7; m[2][1] = 8; m[2][2] = 9;
  TDynamicMatrix<int> m1(m);
  EXPECT_EQ(m, m1);
}

TEST(TDynamicMatrix, copied_matrix_has_its_own_memory) {
  TDynamicMatrix<int> m(2);
  m[0][0] = 42;
  TDynamicMatrix<int> m1(m);
  m1[0][0] = 100;
  EXPECT_EQ(m[0][0], 42);
  EXPECT_EQ(m1[0][0], 100);
}

TEST(TDynamicMatrix, can_get_size) {
  TDynamicMatrix<int> m(4);
  EXPECT_EQ(4u, m.size());
}

TEST(TDynamicMatrix, can_set_and_get_element) {
  TDynamicMatrix<int> m(3);
  m[1][2] = 42;
  EXPECT_EQ(42, m[1][2]);
}

TEST(TDynamicMatrix, throws_when_set_element_with_negative_index) {
  TDynamicMatrix<int> m(3);
  ASSERT_ANY_THROW(m[-1][0] = 4);
  ASSERT_ANY_THROW(m[0][-1] = 4);
}

TEST(TDynamicMatrix, throws_when_set_element_with_too_large_index) {
  TDynamicMatrix<int> m(3);
  ASSERT_ANY_THROW(m[10][0] = 4);
  ASSERT_ANY_THROW(m[0][10] = 4);
}

TEST(TDynamicMatrix, can_assign_matrix_to_itself) {
  TDynamicMatrix<int> m(3);
  m[0][0] = 5;
  m = m;
  EXPECT_EQ(5, m[0][0]);
}

TEST(TDynamicMatrix, can_assign_matrices_of_equal_size) {
  TDynamicMatrix<int> m1(3), m2(3);
  m1[0][0] = 10;
  m2 = m1;
  EXPECT_EQ(10, m2[0][0]);
}

TEST(TDynamicMatrix, assign_operator_change_matrix_size) {
  TDynamicMatrix<int> m1(3), m2(5);
  m1[0][0] = 42;
  m2 = m1;
  EXPECT_EQ(3u, m2.size());
  EXPECT_EQ(42, m2[0][0]);
}

TEST(TDynamicMatrix, can_assign_matrices_of_different_size) {
  TDynamicMatrix<int> m1(2), m2(4);
  m1[0][0] = 1; m1[1][1] = 2;
  m2 = m1;
  EXPECT_EQ(2u, m2.size());
  EXPECT_EQ(1, m2[0][0]);
  EXPECT_EQ(2, m2[1][1]);
}

TEST(TDynamicMatrix, compare_equal_matrices_return_true) {
  TDynamicMatrix<int> m1(2), m2(2);
  m1[0][0] = 1; m1[0][1] = 2; m1[1][0] = 3; m1[1][1] = 4;
  m2[0][0] = 1; m2[0][1] = 2; m2[1][0] = 3; m2[1][1] = 4;
  EXPECT_TRUE(m1 == m2);
}

TEST(TDynamicMatrix, compare_matrix_with_itself_return_true) {
  TDynamicMatrix<int> m(3);
  EXPECT_TRUE(m == m);
}

TEST(TDynamicMatrix, matrices_with_different_size_are_not_equal) {
  TDynamicMatrix<int> m1(3), m2(4);
  EXPECT_FALSE(m1 == m2);
}

TEST(TDynamicMatrix, can_add_matrices_with_equal_size) {
  TDynamicMatrix<int> m1(2), m2(2);
  m1[0][0] = 1; m1[0][1] = 2; m1[1][0] = 3; m1[1][1] = 4;
  m2[0][0] = 10; m2[0][1] = 20; m2[1][0] = 30; m2[1][1] = 40;
  TDynamicMatrix<int> res = m1 + m2;
  EXPECT_EQ(11, res[0][0]); EXPECT_EQ(22, res[0][1]);
  EXPECT_EQ(33, res[1][0]); EXPECT_EQ(44, res[1][1]);
}

TEST(TDynamicMatrix, cant_add_matrices_with_not_equal_size) {
  TDynamicMatrix<int> m1(2), m2(3);
  ASSERT_ANY_THROW(m1 + m2);
}

TEST(TDynamicMatrix, can_subtract_matrices_with_equal_size) {
  TDynamicMatrix<int> m1(2), m2(2);
  m1[0][0] = 10; m1[0][1] = 20; m1[1][0] = 30; m1[1][1] = 40;
  m2[0][0] = 1; m2[0][1] = 2; m2[1][0] = 3; m2[1][1] = 4;
  TDynamicMatrix<int> res = m1 - m2;
  EXPECT_EQ(9, res[0][0]); EXPECT_EQ(18, res[0][1]);
  EXPECT_EQ(27, res[1][0]); EXPECT_EQ(36, res[1][1]);
}

TEST(TDynamicMatrix, cant_subtract_matrixes_with_not_equal_size) {
  TDynamicMatrix<int> m1(2), m2(3);
  ASSERT_ANY_THROW(m1 - m2);
}
