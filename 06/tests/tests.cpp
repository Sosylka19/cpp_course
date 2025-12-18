#include <gtest/gtest.h>
#include "../src/formatter.hpp"

TEST(Function, TestCorrectString)
{
    std::string str{"{1}+{1} = {0}"};
    std::string endString = stringFormatter(str, 2, "one");
    EXPECT_EQ(endString, "one+one = 2");
}
TEST(Function, TestIncorrectBrackets)
{
    std::string str{"{1}+{{1} = {0}"};
    std::string str1{"{1}+{1}} = {7}"};

    EXPECT_THROW(stringFormatter(str, 2, "one"), FormatterException);
    try
    {
        stringFormatter(str, 2, "one");
    } catch(FormatterException& e)
    {
        EXPECT_EQ(std::string(e.what()), "Invalid using of backets placed: 5");
    }

    EXPECT_THROW(stringFormatter(str1, 2, "one"), FormatterException);
    try
    {
        stringFormatter(str1, 2, "one");
    } catch(FormatterException& e)
    {
        EXPECT_EQ(std::string(e.what()), "Invalid using of backets placed: 7");
    }
}
TEST(Function, TestIncorrectNumber)
{
    std::string str{"{1}+{1} = {ee#}"};
    EXPECT_THROW(stringFormatter(str, 2, "one"), FormatterException);
    try
    {
        stringFormatter(str, 2, "one");
    } catch(FormatterException& e)
    {
        EXPECT_EQ(std::string(e.what()), "Invalid number of argument placed: 11");
    }
}

TEST(Function, TestConst)
{
    auto text = stringFormatter("{1}+{1} = {0}", 2, "one");
    EXPECT_EQ(text, "one+one = 2");
}

TEST(Function, TestIncorrectOutOfRange)
{
    std::string str{"{1}+{1} = {7}"};
    EXPECT_THROW(stringFormatter(str, 2, "one"), FormatterException);
    try
    {
        stringFormatter(str, 2, "one");
    } catch(FormatterException& e)
    {
        EXPECT_EQ(std::string(e.what()), "Out of arguments range placed: 11");
    }
}

int main(int argv, char** argc)
{
    testing::InitGoogleTest(&argv, argc);
    return RUN_ALL_TESTS();
}