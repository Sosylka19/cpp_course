#pragma once
#include <ostream>
#include "utilities.h"
#include <iostream>


class Serializer
{
    static constexpr char Separator = ' ';
public:
    Serializer(std::ostream &out): out_(out) {}

    template <class T>
    Error save(T& object)
    {
        return object.serialize(*this);
    }
    
    template <class... ArgsT>
    Error operator()(ArgsT... args)
    {
        return process_all(args...);
    }

    template <class T, class...Tail>
    Error process_all(T& t, Tail... tail)
    {
        Error err = process(t);
        if (err != Error::NoError) return err;

        return process_all(tail...);
    }

    Error process_all()
    {
        return Error::NoError;
    }
    
    template <class T>
    Error process(T &&boolean,
            std::enable_if<is_bool<T>::value>::type* = nullptr)
    {
        if (boolean == true)
        {
            out_ << "true" << Separator;
        }
        else if (boolean == false)
        {
            out_ << "false" << Separator;
            
        }
        else return Error::CorruptedArchive;

        return Error::NoError;
    }

    template <class T>
    Error process(T &&number,
        std::enable_if<is_uint64_t<T>::value>::type* = nullptr)
    {
        out_ << std::to_string(number) << Separator;
        return Error::NoError;
    }
private:
    std::ostream &out_;
};
