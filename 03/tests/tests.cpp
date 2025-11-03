#include "../src/Matrix.h"
#include <gtest/gtest.h>

TEST(MatrixTest, MatrixGetters)
{
    std::size_t h = 3;
    std::size_t w = 4;
    Matrix m(h, w);
    EXPECT_EQ(h, m.GetHeight());
    EXPECT_EQ(w, m.GetWidth());
}

TEST(MatrixTest, TestOperators)
{
    Matrix m(1, 2);
    m[0][0] = 1;
    m[0][1] = 2;
    EXPECT_EQ(m[0][1], 2);
    EXPECT_THROW(m[2][2], std::out_of_range);
    
    m *= 4;
    EXPECT_EQ(m[0][0], 4);
    EXPECT_EQ(m[0][1], 8);

    Matrix m1(1, 2);
    m1[0][0] = 1;
    m1[0][1] = 2;
    EXPECT_EQ(m1!=m, true);
    EXPECT_EQ(m1==m, false);

    Matrix m2 = m1 + m1;
    EXPECT_EQ(m2[0][0], 2);
    EXPECT_EQ(m2[0][1], 4);
}

int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}