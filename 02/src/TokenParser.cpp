#include "TokenParser.h"

void TokenParser::parseChecking(std::string &token, std::uint64_t *number)
{
    try
    {
        (*number) = std::stoi(token);
        //делаю без pos потому что stoi может сьесть минус и pos это не покажет
        if (std::to_string(*number).length() != token.length())
        {
            if (stringCallback_) stringCallback_(token);
        }
        else
        {
            if (digitCallback_) digitCallback_(*number);
        }

    }
    catch(const std::exception& e)
    {
        if (stringCallback_) stringCallback_(token);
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
                std::uint64_t number;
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
        std::uint64_t number;
        parseChecking(token, &number);
    }

    if (endCallback_) endCallback_();
}