#include <string>
#include "stdbool.h"
#include <iostream>

class BigInt
{
public:
    BigInt(const std::string &str);
    ~BigInt();
    BigInt(const BigInt& obj);
    BigInt(BigInt &&obj);

    friend std::ostream& operator<<(std::ostream& os, const BigInt &num);

    BigInt& operator =(BigInt&& obj);
    BigInt& operator =(const BigInt& obj);

    std::size_t GetLength() const;
    int GetSign() const;

    friend BigInt operator +(const BigInt& num, const BigInt& obj);
    friend BigInt operator +(const BigInt& num, int32_t obj);
    friend BigInt operator +(int32_t obj, const BigInt& num);
    friend BigInt operator -(const BigInt& num, const BigInt& obj);
    friend BigInt operator -(const BigInt& num, int32_t obj);
    friend BigInt operator -(int32_t obj, const BigInt& num);
    friend BigInt operator *(const BigInt& num, const BigInt& obj);
    friend BigInt operator *(const BigInt& num, int32_t obj);
    friend BigInt operator *(int32_t obj, const BigInt& num);
    friend BigInt operator -(const BigInt& num);
    // BigInt operator -(int32_t num);

    bool operator >(const BigInt& num) const;
    bool operator <(const BigInt& num) const;
    bool operator <= (const BigInt& num) const;
    bool operator >= (const BigInt& num) const;
    bool operator == (const  BigInt& num) const;
    bool operator != (const BigInt& num) const;

    uint32_t& operator [](std::size_t num);
    const uint32_t& operator [](std::size_t num) const;

private:
    uint32_t* digits_;
    std::size_t size_;
    int sign_;

};