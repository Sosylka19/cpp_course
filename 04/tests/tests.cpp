#include "../src/BigInt.h"
#include <gtest/gtest.h>


TEST(BigIntTest, TestGetters)
{
    BigInt b("123456789012345678901234567890");
    unsigned long long expected_length = 30;
    EXPECT_EQ(b.GetSign(), 1);
    EXPECT_EQ(b.GetLength(), expected_length);
    // EXPECT_THROW(m[2][2], std::out_of_range);
}


TEST(BigIntTest, TestOperators)
{
    BigInt b("123456789012345678901234567890");
    BigInt a("-0");
    BigInt l{"-9"};
    BigInt f_1{"12"};
    BigInt end{"108"};

    BigInt sum = l * (- f_1);
    BigInt c = (a * b) + (-2);
    EXPECT_EQ(sum ==  end, true);
    unsigned long long expected_length = 30;
    EXPECT_EQ(b.GetSign(), 1);
    EXPECT_EQ(b.GetLength(), expected_length);
    
    BigInt d(b+a-c);

    BigInt f = std::move(b);
    EXPECT_EQ(f.GetSign(), 1);
    EXPECT_EQ(f.GetLength(), expected_length);

    EXPECT_EQ(false, f > d);

}

int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}