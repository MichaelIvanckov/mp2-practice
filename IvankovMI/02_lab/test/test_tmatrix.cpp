#include "tmatrix.h"

#include <gtest\gtest.h>

TEST(TDynamicMatrix, can_create_matrix_with_positive_length)
{
	ASSERT_NO_THROW(TDynamicMatrix<int> m(5));
}

TEST(TDynamicMatrix, cant_create_too_large_matrix)
{
	ASSERT_ANY_THROW(TDynamicMatrix<int> m(MAX_MATRIX_SIZE + 1));
}

TEST(TDynamicMatrix, throws_when_create_matrix_with_negative_length)
{
	ASSERT_ANY_THROW(TDynamicMatrix<int> m(-5));
}

TEST(TDynamicMatrix, can_create_copied_matrix)
{
	TDynamicMatrix<int> m(5);

	ASSERT_NO_THROW(TDynamicMatrix<int> m1(m));
}

TEST(TDynamicMatrix, copied_matrix_is_equal_to_source_one)
{
	TDynamicMatrix<int> m(3);
	m[0][0] = 1;
	m[0][1] = 2;
	m[1][0] = 3;
	m[1][1] = 4;

	TDynamicMatrix<int> m1(m);

	EXPECT_TRUE(m == m1);
}

TEST(TDynamicMatrix, copied_matrix_has_its_own_memory)
{
	TDynamicMatrix<int> m(3);
	m[0][0] = 1;

	TDynamicMatrix<int> m1(m);

	m[0][0] = 2;

	EXPECT_EQ(1, m1[0][0]);
}

TEST(TDynamicMatrix, can_get_size_1_method)
{
	TDynamicMatrix<int> m(5);

	EXPECT_EQ(size_t(5), m[0].size());
}

//TEST(TDynamicMatrix, can_get_size_2_method)
//{
//	TDynamicMatrix<int> m(5);
//
//	EXPECT_EQ(size_t(5), m.size());
//}

TEST(TDynamicMatrix, can_set_and_get_element)
{
	TDynamicMatrix<int> m(3);
	m[0][0] = 4;

	EXPECT_EQ(4, m[0][0]);
}

TEST(TDynamicMatrix, throws_when_set_element_with_negative_index_1)
{
	TDynamicMatrix<int> m(3);

	ASSERT_ANY_THROW(m[0].at(-1) = 1);
}

//TEST(TDynamicMatrix, throws_when_set_element_with_negative_index_2)
//{
//	TDynamicMatrix<int> m(3);
//
//	ASSERT_ANY_THROW(m.at(-1)[0] = 1);
//}
//
//TEST(TDynamicMatrix, throws_when_set_element_with_negative_index_3)
//{
//	TDynamicMatrix<int> m(3);
//
//	ASSERT_ANY_THROW(m.at(0, -1) = 1);
//}

TEST(TDynamicMatrix, throws_when_set_element_with_too_large_index_1)
{
	TDynamicMatrix<int> m(3);

	ASSERT_ANY_THROW(m[0].at(m[0].size()) = 1);
}

//TEST(TDynamicMatrix, throws_when_set_element_with_too_large_index_2)
//{
//	TDynamicMatrix<int> m(3);
//
//	ASSERT_ANY_THROW(m.at(0, m.size()) = 1);
//}

TEST(TDynamicMatrix, can_assign_matrix_to_itself)
{
	TDynamicMatrix<int> m(3);
	m[0][0] = 7;

	TDynamicMatrix<int>& ref = m; //todo
	ASSERT_NO_THROW(m = ref);

	EXPECT_EQ(7, m[0][0]);
}

TEST(TDynamicMatrix, can_assign_matrices_of_equal_size)
{
	TDynamicMatrix<int> m1(3);
	TDynamicMatrix<int> m2(3);

	m2[0][0] = 1;
	m2[0][1] = 2;
	m2[1][0] = 3;
	m2[1][1] = 4;

	m1 = m2;

	EXPECT_TRUE(m1 == m2);
}

TEST(TDynamicMatrix, assign_operator_change_matrix_size_1)
{
	TDynamicMatrix<int> m1(2);
	TDynamicMatrix<int> m2(4);

	m2[3][3] = 9;

	m1 = m2;

	EXPECT_EQ(size_t(4), m1[0].size());  //todo
	EXPECT_TRUE(m1 == m2);
}

//TEST(TDynamicMatrix, assign_operator_change_matrix_size_2)
//{
//	TDynamicMatrix<int> m1(2);
//	TDynamicMatrix<int> m2(4);
//
//	m2[3][3] = 9;
//
//	m1 = m2;
//
//	EXPECT_EQ(size_t(4), m1.size()); //todo
//	EXPECT_TRUE(m1 == m2);
//}

TEST(TDynamicMatrix, can_assign_matrices_of_different_size_1)
{
	TDynamicMatrix<int> m1(2);
	TDynamicMatrix<int> m2(4);

	m2[0][0] = 1;
	m2[1][0] = 2;
	m2[2][0] = 3;
	m2[3][0] = 4;

	m1 = m2;

	EXPECT_EQ(size_t(4), m1[0].size()); //todo
	EXPECT_TRUE(m1 == m2);
}

//TEST(TDynamicMatrix, can_assign_matrices_of_different_size_2)
//{
//	TDynamicMatrix<int> m1(2);
//	TDynamicMatrix<int> m2(4);
//
//	m2[0][0] = 1;
//	m2[1][1] = 2;
//	m2[2][2] = 3;
//	m2[3][3] = 4;
//
//	m1 = m2;
//
//	EXPECT_EQ(size_t(4), m1.size()); //todo
//	EXPECT_TRUE(m1 == m2);
//}

TEST(TDynamicMatrix, compare_equal_matrices_return_true)
{
	TDynamicMatrix<int> m1(3);
	TDynamicMatrix<int> m2(3);

	m1[0][0] = 1;
	m1[0][1] = 2;
	m1[1][0] = 3;
	m1[1][1] = 4;

	m2[0][0] = 1;
	m2[0][1] = 2;
	m2[1][0] = 3;
	m2[1][1] = 4;

	EXPECT_TRUE(m1 == m2);
}

TEST(TDynamicMatrix, compare_matrix_with_itself_return_true)
{
	TDynamicMatrix<int> m(3);
	m[0][0] = 1;
	m[0][1] = 2;
	m[1][0] = 3;
	m[1][1] = 4;

	EXPECT_TRUE(m == m);
}

TEST(TDynamicMatrix, matrices_with_different_size_are_not_equal)
{
	TDynamicMatrix<int> m1(2);
	TDynamicMatrix<int> m2(3);

	EXPECT_FALSE(m1 == m2);
}

TEST(TDynamicMatrix, can_add_matrices_with_equal_size)
{
	TDynamicMatrix<int> m1(3);
	TDynamicMatrix<int> m2(3);

	m1[0][0] = 1;
	m1[0][1] = 2;
	m1[1][0] = 3;
	m1[1][1] = 4;

	m2[0][0] = 5;
	m2[0][1] = 6;
	m2[1][0] = 7;
	m2[1][1] = 8;

	TDynamicMatrix<int> expected(3);
	expected[0][0] = 6;
	expected[0][1] = 8;
	expected[1][0] = 10;
	expected[1][1] = 12;

	EXPECT_TRUE(m1 + m2 == expected);
}

TEST(TDynamicMatrix, cant_add_matrices_with_not_equal_size)
{
	TDynamicMatrix<int> m1(2);
	TDynamicMatrix<int> m2(3);

	ASSERT_ANY_THROW(m1 + m2);
}

TEST(TDynamicMatrix, can_subtract_matrices_with_equal_size)
{
	TDynamicMatrix<int> m1(3);
	TDynamicMatrix<int> m2(3);

	m1[0][0] = 5;
	m1[0][1] = 6;
	m1[1][0] = 7;
	m1[1][1] = 8;

	m2[0][0] = 1;
	m2[0][1] = 2;
	m2[1][0] = 3;
	m2[1][1] = 4;

	TDynamicMatrix<int> expected(3);
	expected[0][0] = 4;
	expected[0][1] = 4;
	expected[1][0] = 4;
	expected[1][1] = 4;

	EXPECT_TRUE(m1 - m2 == expected);
}

TEST(TDynamicMatrix, cant_subtract_matrixes_with_not_equal_size)
{
	TDynamicMatrix<int> m1(2);
	TDynamicMatrix<int> m2(3);

	ASSERT_ANY_THROW(m1 - m2);
}

TEST(TDynamicMatrix, can_multyply_matrices_with_equal_size)
{
	TDynamicMatrix<int> m1(3);
	TDynamicMatrix<int> m2(3);

	m1[0][0] = 5;
	m1[0][1] = 6;
	m1[1][0] = 7;
	m1[2][0] = 8;

	m2[0][0] = 1;
	m2[0][1] = 2;
	m2[1][0] = 3;
	m2[2][0] = 4;

	TDynamicMatrix<int> expected(3);
	expected[0][0] = 5;
	expected[0][1] = 28;
	expected[1][0] = 21;
	expected[2][0] = 32;

	EXPECT_TRUE(m1 * m2 == expected);
}

TEST(TDynamicMatrix, cant_multyply_matrixes_with_not_equal_size)
{
	TDynamicMatrix<int> m1(2);
	TDynamicMatrix<int> m2(3);

	ASSERT_ANY_THROW(m1 * m2);
}

TEST(TDynamicMatrix, can_multyply_matrix_and_vector_with_equal_size)
{
	TDynamicMatrix<int> m1(3);
	TDynamicVector<int> v(3);

	m1[0][0] = 1;
	m1[0][1] = 1;
	m1[1][0] = 2;
	m1[1][1] = 2;
	m1[2][0] = 3;

	v[0] = 1;
	v[1] = 2;
	v[2] = 3;

	TDynamicVector<int> expected(3);
	expected[0] = 3;
	expected[1] = 10;
	expected[2] = 9;

	EXPECT_TRUE(m1 * v == expected);
}

TEST(TDynamicMatrix, cant_multyply_matrix_and_vector_with_not_equal_size)
{
	TDynamicMatrix<int> m1(2);
	TDynamicVector<int> v(3);

	ASSERT_ANY_THROW(m1 * v);
}