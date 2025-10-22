#include "Matrix.h"

Matrix::Matrix(std::size_t height, std::size_t width):
    height_(height), 
    width_(width)
    {
        data_.resize(height_);
        for (std::size_t i = 0; i < height_; i++)
        {
            data_[i].resize(width_);
        }
    }

std::size_t Matrix::GetHeight() const
{
    return height_;
}

std::size_t Matrix::GetWidth() const
{
    return width_;
}

int32_t& Matrix::operator()(std::size_t row,std::size_t col)
{
    if (height_ <= row || width_ <= col) throw std::out_of_range("");
    return data_[row][col];
}

Matrix& Matrix::operator *= (int32_t num) noexcept
{
    for (std::size_t i = 0; i < height_; i++)
    {
        for (std::size_t j = 0; j < width_; j++)
        {
            data_[i][j] = data_[i][j] * num;
        }
    }
    return *this;
}

bool Matrix::operator == (const Matrix &other) const
{
    if (height_!= other.height_ || width_ != other.width_) return false;
    int flag = 1;
    for (std::size_t i = 0; i < height_; i++)
    {
        for (std::size_t j = 0; j < width_; j++)
        {
            if (data_[i][j] != other.data_[i][j]) flag = 0;
        }
    }

    return flag == 1 ? true: false;
}

bool Matrix::operator != (const Matrix &other) const
{
    return !(*this == other);
}
