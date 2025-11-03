#include "TokenParser.h"
#include <iostream>

void TokenParser::parseChecking(std::string &token, std::uint64_t *number)
{

    std::size_t it = 0;
    while (it < token.length() && 0 <= (token[it] - '0') && (token[it] - '0') <= 9)
    {
        std::uint64_t num = (0 <= (token[it] - '0') && (token[it] - '0') <= 9) ? (token[it] - '0'): -1;
        (*number) *= 10;
        (*number) += num;
        it++;
    }
    if (it != token.length())
    {
        if (stringCallback_) stringCallback_(token);
    }
    else
    {
        if (digitCallback_) digitCallback_(*number); 
    }
}

void TokenParser::SetStartCallback(std::function<void()> start)
{   
    startCallback_ = start;
}

void TokenParser::SetEndCallback(std::function<void()> end)
{
    endCallback_ = end;
}

void TokenParser::SetDigitTokenCallback(std::function<void(std::uint64_t)> digit)
{
    digitCallback_ = digit;
}

void TokenParser::SetStringTokenCallback(std::function<void(std::string)> string)
{
    stringCallback_ = string;
}

void TokenParser::Parse(const std::string &line)
{
    auto it = line.cbegin();
    auto end = line.cend(); 
    std::string token;

    if (startCallback_) startCallback_();
    while(it != end)
    {
        if (*it == ' ' || *it == '\n' || *it == '\t')
        {
            if (!token.empty())
            {
                std::uint64_t number{0};
                parseChecking(token, &number);
                token.clear();
            }
        }
        else
        {
            token += *it;
        }
        ++it;
    }

    if (!token.empty())
    {
        std::uint64_t number{0};
        parseChecking(token, &number);
    }

    if (endCallback_) endCallback_();
}

// class Mock: public TokenParser
// {
// public:
//     std::string start;
//     std::string end;
//     std::vector <uint64_t> digits;
//     std::vector <std::string> strokes;
//     std::string line{"418 bin3 418b   h   \nbla"};

//     void all()
//     {
//         SetStartCallback([&](){start = "Start parsing";});
//         SetEndCallback([&](){end = "End parsing";});
//         SetDigitTokenCallback([&](std::uint64_t num){digits.push_back(num);});
//         SetStringTokenCallback([&](std::string str){strokes.push_back(str);});
//     }

//     void undeclareStart()
//     {
//         SetEndCallback([&](){end = "End parsing";});
//         SetDigitTokenCallback([&](std::uint64_t num){digits.push_back(num);});
//         SetStringTokenCallback([&](std::string str){strokes.push_back(str);});
//     }

//     void undeclareEnd()
//     {
//         SetStartCallback([&](){start = "Start parsing";});
//         SetDigitTokenCallback([&](std::uint64_t num){digits.push_back(num);});
//         SetStringTokenCallback([&](std::string str){strokes.push_back(str);});
//     }

//     void undeclareDigits()
//     {
//         SetStartCallback([&](){start = "Start parsing";});
//         SetEndCallback([&](){end = "End parsing";});
//         SetStringTokenCallback([&](std::string str){strokes.push_back(str);});
//     }

//     void undeclareStrings()
//     {
//         SetStartCallback([&](){start = "Start parsing";});
//         SetEndCallback([&](){end = "End parsing";});
//         SetDigitTokenCallback([&](std::uint64_t num){digits.push_back(num);});
//     }
// };

// int main()
// {
//     Mock parser;
//     parser.all();
//     std::vector<std::string> strokes_true{"bin3", "418b", "h", "bla"};
//     std::vector<std::uint64_t> digits_true{418};
//     std::cout << (digits_true == parser.digits) << std::endl;

// }                                                                       