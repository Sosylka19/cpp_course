#include "../src/TokenParser.h"
#include <gtest/gtest.h>

class Mock: public TokenParser
{
public:
    std::string start;
    std::string end;
    std::vector <uint64_t> digits;
    std::vector <std::string> strokes;
    std::string line{"418 bin3 01 418b   h   \nbla"};

    void all()
    {
        SetStartCallback([&](){start = "Start parsing";});
        SetEndCallback([&](){end = "End parsing";});
        SetDigitTokenCallback([&](std::uint64_t num){digits.push_back(num);});
        SetStringTokenCallback([&](std::string str){strokes.push_back(str);});
    }

    void undeclareStart()
    {
        SetEndCallback([&](){end = "End parsing";});
        SetDigitTokenCallback([&](std::uint64_t num){digits.push_back(num);});
        SetStringTokenCallback([&](std::string str){strokes.push_back(str);});
    }

    void undeclareEnd()
    {
        SetStartCallback([&](){start = "Start parsing";});
        SetDigitTokenCallback([&](std::uint64_t num){digits.push_back(num);});
        SetStringTokenCallback([&](std::string str){strokes.push_back(str);});
    }

    void undeclareDigits()
    {
        SetStartCallback([&](){start = "Start parsing";});
        SetEndCallback([&](){end = "End parsing";});
        SetStringTokenCallback([&](std::string str){strokes.push_back(str);});
    }

    void undeclareStrings()
    {
        SetStartCallback([&](){start = "Start parsing";});
        SetEndCallback([&](){end = "End parsing";});
        SetDigitTokenCallback([&](std::uint64_t num){digits.push_back(num);});
    }
};

TEST(Parser, DoesParserWork)
{
    Mock parser;
    parser.all();
    std::vector<std::string> strokes_true{"bin3", "418b", "h", "bla"};
    std::vector<std::uint64_t> digits_true{418, 1};

    parser.Parse(parser.line);
    EXPECT_EQ(parser.start,"Start parsing");
    EXPECT_EQ(parser.end, "End parsing");
    EXPECT_EQ(parser.digits, digits_true);
    EXPECT_EQ(parser.strokes, strokes_true);
}

TEST(Parser, DoesUndeclareStart)
{
    Mock parser;
    parser.undeclareStart();
    std::vector<std::string> strokes_true{"bin3", "418b", "h", "bla"};
    std::vector<std::uint64_t> digits_true{418, 1};

    parser.Parse(parser.line);
    EXPECT_EQ(parser.start,"");
    EXPECT_EQ(parser.end, "End parsing");
    EXPECT_EQ(parser.digits, digits_true);
    EXPECT_EQ(parser.strokes, strokes_true);
}

TEST(Parser, DoesUndeclareEnd)
{
    Mock parser;
    parser.undeclareEnd();
    std::vector<std::string> strokes_true{"bin3", "418b", "h", "bla"};
    std::vector<std::uint64_t> digits_true{418, 1};

    parser.Parse(parser.line);
    EXPECT_EQ(parser.start,"Start parsing");
    EXPECT_EQ(parser.end, "");
    EXPECT_EQ(parser.digits, digits_true);
    EXPECT_EQ(parser.strokes, strokes_true);
}

TEST(Parser, DoesUndeclareDigits)
{
    Mock parser;
    parser.undeclareDigits();
    std::vector<std::string> strokes_true{"bin3", "418b", "h", "bla"};
    std::vector<std::uint64_t> digits_true{};

    parser.Parse(parser.line);
    EXPECT_EQ(parser.start,"Start parsing");
    EXPECT_EQ(parser.end, "End parsing");
    EXPECT_EQ(parser.digits, digits_true);
    EXPECT_EQ(parser.strokes, strokes_true);
}

TEST(Parser, DoesUndeclareString)
{
    Mock parser;
    parser.undeclareStrings();
    std::vector<std::string> strokes_true{};
    std::vector<std::uint64_t> digits_true{418, 1};

    parser.Parse(parser.line);
    EXPECT_EQ(parser.start,"Start parsing");
    EXPECT_EQ(parser.end, "End parsing");
    EXPECT_EQ(parser.digits, digits_true);
    EXPECT_EQ(parser.strokes, strokes_true);
}

int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
