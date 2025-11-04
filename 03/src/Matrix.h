#include <vector>
#include "stdbool.h"
#include <iostream>

class Matrix
{
    class ProxyRow
    {
    public:
        ProxyRow(int32_t* data);
        ProxyRow() = default;
        int32_t& operator[](std::size_t col);
        int32_t* get_row_data();
    private:
        int32_t *row_data_;
    };
public: 
    Matrix(std::size_t height, std::size_t width);
    ~Matrix();

    std::size_t GetHeight() const;
    std::size_t GetWidth() const;

    ProxyRow& operator[](std::size_t row);
    Matrix& operator *= (int32_t num) noexcept;
    bool operator == (Matrix &other);
    bool operator != (Matrix &other);
    Matrix operator + (Matrix &other) const;
    Matrix& operator += (const Matrix &other);
    friend std::ostream& operator <<(std::ostream& os, Matrix const &obj);
    friend std::istream& operator >>(std::istream& os, Matrix const &obj);
private:
    std::size_t height_{0};
    std::size_t width_{0};
    ProxyRow *data_;
    
};