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
        std::free(startPtr);
    }

    template<class U>
    constexpr Allocator(const Allocator <U>&) noexcept {}

    void makeAllocator(std::size_t maxSize)
    {
        std::free(startPtr);
        startPtr = endPtr = usePtr = nullptr;
        if (maxSize > std::numeric_limits<std::size_t>::max() / sizeof(T))
            throw std::bad_array_new_length();

        startPtr = static_cast<T*>(std::malloc(maxSize * sizeof(T)));
        if (!startPtr) throw std::bad_alloc();

        
        usePtr = startPtr;
        endPtr = startPtr + maxSize;
    } // allocate signed size of memory

    T* alloc(std::size_t size)
    {
        if (!usePtr && endPtr - usePtr >= size)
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