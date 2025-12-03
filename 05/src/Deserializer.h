#pragma once
#include <istream>
#include "utilities.h"





class Deserializer
{
public:
    Deserializer(std::istream &is): is_(is) {}

    template <class T>
    Error load(T& object)
    {
        // int a, b;
        // std::string s;
        // is_ >> a >> s >> b;
        // if (s != "true" && s != "false")
        // {
        //     return Error::CorruptedArchive;
        // }
        return object.deserialize(*this);
    }

    template <class... ArgsT>
    Error operator()(ArgsT&... args)
    {
        return process_all(args...);
    }


    template <class T, class... Tail>
    Error process_all(T& t, Tail&... tail)
    {
        Error err = process(t);
        if (err != Error::NoError) return err;
        return process_all(tail...);
    }

    Error process_all()
    {
        return Error::NoError;
    }


    template <typename T>
    Error process(T &boolean,
            typename std::enable_if<is_bool<T>::value>::type* = nullptr)
    {
        std::string text;
        is_ >> text;

        if (text == "true")
        {
            boolean = true;
        }
        else if (text == "false")
        {
            boolean = false;
        }
        else return Error::CorruptedArchive;

        return Error::NoError;
    
    }
    template <typename T>
    Error process(T &number,
            typename std::enable_if<is_uint64_t<T>::value>::type* = nullptr)
    {
        std::string text;
        is_ >> text;
        
        number = std::stoull(text);
        if (std::to_string(number) != text)
        {
            return Error::CorruptedArchive;
        }
        return Error::NoError;
    }
private:
    std::istream &is_;
};