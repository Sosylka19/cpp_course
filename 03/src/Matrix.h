#include <vector>
#include "stdbool.h"

class Matrix
{
public: 
    Matrix(std::size_t height, std::size_t width);
    ~Matrix() = default;

    std::size_t GetHeight() const;
    std::size_t GetWidth() const;

    int32_t& operator()(std::size_t row,std::size_t col);
    Matrix& operator *= (int32_t num) noexcept;
    bool operator == (const Matrix &other) const;
    bool operator != (const Matrix &other) const;
    
private:
    std::size_t height_{0};
    std::size_t width_{0};
    std::vector<std::vector<int32_t>> data_;
    
};