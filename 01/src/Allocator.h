#pragma once

#include <cstdlib>
#include <limits>
#include <new>

template<class T>
class MyAllocator
{
    //Allocator with linear memory allocarion strategy

private:
    T *startPtr=nullptr, *usePtr=nullptr, *endPtr=nullptr;

public:

    MyAllocator() = default;

    ~MyAllocator()
    {
        ::operator delete(startPtr);
    }

    //запретил копирование, разрешить только перемещение
    MyAllocator(const MyAllocator&) = delete;
    MyAllocator& operator=(const MyAllocator&) = delete;
    MyAllocator(MyAllocator&& other) noexcept
    : startPtr(other.startPtr),
    usePtr(other.usePtr),
    endPtr(other.endPtr)
    
    {
        other.usePtr = nullptr;
        other.endPtr = nullptr;
        other.startPtr = nullptr;
    }
    MyAllocator& operator=(MyAllocator&& other) noexcept
    {
        if (this != &other)
        {
            ::operator delete(startPtr);

            usePtr = other.usePtr;
            endPtr = other.endPtr;
            startPtr = other.startPtr;

            other.usePtr = nullptr;
            other.endPtr = nullptr;
            other.startPtr = nullptr;

        }
        return *this;
    }

    void makeAllocator(std::size_t maxSize)
    {
        if (startPtr) ::operator delete(startPtr);

        startPtr = endPtr = usePtr = nullptr;
        if (maxSize >= std::numeric_limits<std::size_t>::max() / sizeof(T))
            throw std::bad_array_new_length();

        startPtr = static_cast<T*>(operator new(sizeof(T) * maxSize));

        
        usePtr = startPtr;
        endPtr = startPtr + maxSize;
    } // allocate signed size of memory

    T* alloc(std::size_t size)
    {
        if (usePtr && static_cast<std::size_t>(endPtr - usePtr) >= size)
        {
            auto tmpPtr = usePtr;
            usePtr += size;
            return tmpPtr;
        }
        return nullptr;
    } // return ptr on block or nullptr, if there is not enough place

    void reset()
    {
        usePtr = startPtr;
    } // accept to use memory again
};