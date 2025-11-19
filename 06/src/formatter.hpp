#include "exception.hpp"
#include <stack>
#include <type_traits>
#include <iostream>

template <class T>
concept OutType = 
    requires(T a)
    {
        std::cout << a;
    };

template <OutType T, OutType... ArgsT>
std::variant<int, long long, char, std::string, double, float> recursiveAccess(std::size_t index, std::size_t neededIndex, T t, ArgsT... args)
{
    if (neededIndex == index)
    {
        return t;
    }
    if constexpr(sizeof...(args) == 0)
    {
        throw FormatterException("Out of range", -1);
    }
    else
    {
        return recursiveAccess(index+1, neededIndex, args...);
    }
}

bool checkNumber(std::string &str)
{
    for (auto currentIndex: str)
    {
        if ((currentIndex - '0') < 0 || (currentIndex - '0') > 9) return false;
    }
    return true;
}

template <class ...ArgsT>
std::string stringFormatter(std::string& string, ArgsT... args)
{
    std::size_t numberArgs = sizeof...(args);
    //0 for '{'; 1 for '}'
    std::stack<std::pair<std::size_t, bool>> brackets;
    std::string endString{""};

    for (std::size_t currentIndex = 0; currentIndex < string.length(); currentIndex++)
    {
        if (string[currentIndex] == '{')
        {
            if (brackets.size() > 0 && brackets.top().second == 0)
            {
                throw FormatterException("Invalid braket", currentIndex);
            }
            brackets.push({currentIndex, 0});
        }
        else if (string[currentIndex] == '}')
        {
            if (brackets.size() == 0)
            {
                throw FormatterException("Invalid braket", currentIndex);
            }
            if (brackets.size() > 0 && brackets.top().second == 1)
            {
                throw FormatterException("Invalid braket", currentIndex);
            }
            std::size_t lastIndex = brackets.top().first;
            std::string str = string.substr(lastIndex + 1, currentIndex - (lastIndex + 1));
            if (checkNumber(str))
            {
                std::size_t num = std::stoi(str);
                if (numberArgs < num) throw FormatterException("Out of range", lastIndex + 1);
                
                std::variant<int, long long, char, std::string, double, float> b = recursiveAccess(0, num, args...);
                endString += std::visit([](auto&& arg){
                    using B = std::decay_t<decltype(arg)>;
                    if constexpr (std::is_same_v<B, std::string>) return arg;
                    else if constexpr (std::is_same_v<B, char>) return std::string(1, arg);
                    else return std::to_string(arg);
                }, b);
            }
            else
            {
                throw FormatterException("Invalid number", lastIndex + 1);
            }
            brackets.pop();
        }
        if (brackets.size() == 0 && string[currentIndex] != '}') endString += std::string(1, string[currentIndex]);

    }
    return endString;
}
