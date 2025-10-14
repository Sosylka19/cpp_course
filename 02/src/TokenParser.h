#include <string>
#include <sstream>
#include <iostream>
#include <vector>
#include <iterator>
#include <typeinfo>

class TokenParser
{
private:
    std::function<void()> startCallback_ = nullptr;
    std::function<void()> endCallback_ = nullptr;
    std::function<void(std::uint64_t)> digitCallback_ = nullptr;
    std::function<void(std::string)> stringCallback_ = nullptr;

    void parseChecking(std::string &token, std::uint64_t *number);

public:
    TokenParser() = default;

    void SetStartCallback(std::function<void()> start);

    void SetEndCallback(std::function<void()> end);

    void SetDigitTokenCallback(std::function<void(std::uint64_t)> digit);

    void SetStringTokenCallback(std::function<void(std::string)> string);

    void Parse(const std::string &line);

};
