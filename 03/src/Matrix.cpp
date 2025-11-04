#include "Matrix.h"

Matrix::ProxyRow::ProxyRow(int32_t* data):
    row_data_(data) {}

int32_t& Matrix::ProxyRow::operator[](std::size_t col)
{
    return row_data_[col];
}

Matrix::ProxyRow::~ProxyRow()
{
    if (row_data_) delete[] row_data_;
}

Matrix::~Matrix()
{
    if (data_) delete[] data_;
}

Matrix::Matrix(std::size_t height, std::size_t width)
{
    if (height > 0 && width > 0)
    {
        height_ = height;
        width_ = width;
    }
    data_ = new ProxyRow[width_];
    for (std::size_t i =0; i < width_; i++)
    {
        auto tmp = new int32_t[height_];
        ProxyRow tmp_row(tmp);
        data_[i] = tmp_row;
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

Matrix::ProxyRow& Matrix::operator[](std::size_t row)
{
    if (height_ <= row) throw std::out_of_range("");
    return data_[row];
}

Matrix& Matrix::operator *= (int32_t num) noexcept
{
    for (std::size_t i = 0; i < height_; i++)
    {
        for (std::size_t j = 0; j < width_; j++)
        {
            (*this)[i][j] *= num;
        }
    }
    return *this;
}

bool Matrix::operator == (Matrix &other)
{
    if (height_!= other.height_ || width_ != other.width_) return false;
    for (std::size_t i = 0; i < height_; i++)
    {
        for (std::size_t j = 0; j < width_; j++)
        {
            if ((*this)[i][j] != other[i][j]) return false;
        }
    }

    return true;
}

bool Matrix::operator != (Matrix &other)
{
    return !((*this) == other);
}

Matrix Matrix::operator + (Matrix &other) const
{
    if (other.height_ != height_ || other.width_ != width_) throw std::invalid_argument("Inappropriate sizes");
    Matrix new_matrix(height_, width_);
    for (std::size_t i = 0; i < height_; i++ )
    {
        for (std::size_t j = 0; j < width_; j++)
        {
            new_matrix[i][j] = data_[i][j] + other.data_[i][j];
        }
    }
    return new_matrix;
}

Matrix& Matrix::operator += (const Matrix &other)
{
    if (other.height_ != height_ || other.width_ != width_) std::invalid_argument("Inappropriate sizes");
    for (std::size_t i = 0; i < height_; i++ )
    {
        for (std::size_t j = 0; j < width_; j++)
        {
            data_[i][j] = data_[i][j] + other.data_[i][j];
        }
    }
    return *this;
}

std::ostream& operator <<(std::ostream& os, Matrix const &obj)
{
    for (std::size_t i = 0; i < obj.height_; i++ )
    {
        for (std::size_t j = 0; j < obj.width_; j++)
        {
            os << obj.data_[i][j];
        }
    }
    return os;
}


std::istream& operator >>(std::istream& is, Matrix &obj)
{
    std::string str;
    std::size_t rows = 0;
    
    std::size_t r;
    std::size_t c;

    if (!(is >> r >> c))
    {
        is.setstate(std::ios::failbit);
        return is;
    }

    Matrix tmp(r, c);
    while(getline(is, str))
    {
        std::size_t it = 0;
        while(it < str.length())
        {
            int num = (str[it] - '0');
            int flag = num <= 9 && num >= 0;
            if (flag)
            {
                tmp[rows][it] = num;
            }
            it++;
        }
        rows++;
    }
    obj = std::move(tmp);
    return is;
}
