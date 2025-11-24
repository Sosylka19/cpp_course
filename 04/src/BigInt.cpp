#include "BigInt.h"

std::string remove_zeros(const std::string &str)
{
    if (str.empty()) throw std::invalid_argument("Empty string");
    std::size_t i = 0;
    while (i < str.length() - 1 && str[i] == '0')
    {
        i++;
    }
    return str.substr(i, str.length() - i);
}

bool is_zero(const std::string &str)
{
    if (str.empty()) throw std::invalid_argument("Empty string");
    std::string s;
    if (str[0] == '-') s = str.substr(1, str.length() - 1);
    if (str == "-") return false;
    else s = str;
    for (char c : s)
    {
        if (c != '0') return false;
    }
    return true;
}

BigInt::BigInt(const std::string &str)
{
    if (is_zero(str))
    {
        size_ = 1;
        digits_ = new uint32_t[1];
        digits_[0] = 0;
        sign_ = 1;
        return;
    }

    std::string str_copy;
    if (str[0] == '-')
    {
        str_copy = remove_zeros(str.substr(1, str.length() - 1));
        sign_ = -1;
    }
    else
    {
        str_copy = remove_zeros(str);
        sign_ = 1;
    }

    size_ = str_copy.length();
    digits_ = new uint32_t[size_];
    
    for (std::size_t i = 0; i < str_copy.length(); i++)
    {
        if (!isdigit(str_copy[i])) throw std::invalid_argument("Invalid string format");
        digits_[i] = str_copy[i] - '0';
    }
}

BigInt::BigInt(const BigInt& obj)
{
    size_ = obj.size_;
    digits_ = new uint32_t[size_];
    sign_ = obj.sign_;
    for (std::size_t i = 0; i < size_; i++)
    {
        digits_[i] = obj[i];
    }
}

BigInt::BigInt(BigInt&& obj): 
    digits_(obj.digits_),size_(obj.size_), sign_(obj.sign_)
{
    obj.digits_ = nullptr;
    obj.size_ = 0;
    obj.sign_ = 0;
}

std::ostream& operator<<(std::ostream& os,  BigInt const &num)
{
    if (num.sign_ == -1) os << '-';

    for (std::size_t i = 0; i < num.size_; i++)
    {
        os << num[i];
    }
    return os;
}

BigInt& BigInt::operator =(BigInt&& obj)
{
    if (this != &obj)
    {
        delete[] this->digits_;
        this->sign_ = 1;
        this->size_ = 0;
        size_ = obj.size_;
        digits_ = obj.digits_;
        sign_ = obj.sign_;

        obj.digits_ = nullptr;
        obj.size_ = 0;
        obj.sign_ = 1;
    }
    return *this;
}

BigInt& BigInt::operator =(const BigInt& obj)
{
    if (this != &obj)
    {
    delete[] this->digits_;
    this->sign_ = 1;
    this->size_ = 0;

    size_ = obj.size_;
    digits_ = new uint32_t[size_];
    sign_ = obj.sign_;
    for (std::size_t i = 0; i < size_; i++)
    {
        digits_[i] = obj[i];
    }
    }
    
    return *this;
}


BigInt operator +(const BigInt &num_first, const BigInt& num_sec)
{
    std::size_t size_first = num_first.size_;
    std::size_t size_sec = num_sec.size_;
    std::string str_view_first;
    std::string str_view_sec;
    int max_size = std::max(size_first, size_sec);
    int diff = size_sec - size_first;
    diff = std::abs(diff);
    uint32_t suppl_first_arr[max_size];
    uint32_t suppl_sec_arr[max_size];
    if (size_sec > size_first)
    {
        for (int i = 0; i < max_size; i++)
        {
            if (i < diff)
            {
                suppl_first_arr[i] = 0;
            }
            else
            {
                suppl_first_arr[i] = num_first[i - diff];
            }
            suppl_sec_arr[i] = num_sec[i];
        }
    }
    else if (size_sec < size_first)
    {
        for (int i = 0; i < max_size; i++)
        {
            if (i < diff)
            {
                suppl_sec_arr[i] = 0;
            }
            else
            {
                suppl_sec_arr[i] = num_sec[i - diff];
            }
            suppl_first_arr[i] = num_first[i];
        }
    }
    else
    {
        for (int i = 0; i < max_size; i++)
        {
            suppl_sec_arr[i] = num_sec[i];
            suppl_first_arr[i] = num_first[i];
        }
    }

    std::string end_num;
    std::string end_sign;
    if (num_sec.sign_ != num_first.sign_)
    {
        int t = 0, s;
        if (size_sec == static_cast<std::size_t>(max_size) && size_first == static_cast<std::size_t>(max_size))
        {
            if ((num_first.sign_ == -1 && num_first < num_sec) || (num_first.sign_ == 0 && num_first > num_sec))
            {
                if (num_first.sign_ == -1) end_sign = "-";
                else end_sign = "";
                for (int i = max_size - 1; i >= 0; i--)
                {
                    s = suppl_first_arr[i] - suppl_sec_arr[i] + t;
                    if (s < 0)
                    {
                        s += 10;
                        t = -1;
                    }
                    else
                    {
                        t = 0;
                    }
                    end_num += std::to_string(s);
                }
            }
            else 
            {
                if (num_sec.sign_ == -1) end_sign = "-";
                else end_sign = "";
                for (int i = max_size - 1; i >= 0; i--)
                {
                    s = suppl_sec_arr[i] - suppl_first_arr[i] + t;
                    if (s < 0)
                    {
                        s += 10;
                        t = -1;
                    }
                    else
                    {
                        t = 0;
                    }
                    end_num += std::to_string(s);
                }
            }
        }   
        else if (size_sec == static_cast<std::size_t>(max_size))
        {
            if (num_sec.sign_ == -1) end_sign = "-";
            else end_sign = "";
            for (int i = max_size - 1; i >= 0; i--)
            {
                s = suppl_sec_arr[i] - suppl_first_arr[i] + t;
                if (s < 0)
                {
                    s += 10;
                    t = -1;
                }
                else
                {
                    t = 0;
                }
                end_num += std::to_string(s);
            }
        }
        else
        {
            end_sign = num_first.sign_ == -1 ? "-": "";
            for (int i = max_size - 1; i >= 0; i--)
            {
                s = suppl_first_arr[i] - suppl_sec_arr[i] + t;
                if (s < 0)
                {
                    s += 10;
                    t = -1;
                }
                else
                {
                    t = 0;
                }
                end_num += std::to_string(s);
            }
        }
    }
    else
    {
        int t = 0, s;
        end_sign = num_first.sign_ == -1 ? "-": "";
        for (int i = max_size - 1; i >= 0; i--)
        {
            s = suppl_first_arr[i] + suppl_sec_arr[i] + t;

            // std::cout << s;
            if (s > 9)
            {
                s -= 10;
                t = 1;
            }
            else
            {
                t = 0;
            }
            end_num += std::to_string(s);
        }
        if (t > 0)
        {
            end_num += std::to_string(t);
        }
    }
    end_num += end_sign;
    std::reverse(end_num.begin(), end_num.end());
    BigInt tmp(end_num);
    return tmp;
}

BigInt operator +(const BigInt &num_first, int32_t num_sec)
{
    BigInt tmp(std::to_string(num_sec));
    return num_first + tmp;
}

BigInt operator +(int32_t num_sec, const BigInt &num_first)
{
    BigInt tmp(std::to_string(num_sec));
    return tmp + num_first;
}

// BigInt BigInt::operator -(int32_t num)
// {
//     std::cout << "g" << "\n";
//     num = -(num);
//     BigInt tmp(std::to_string(num));
//     return tmp;
// }

BigInt operator -(const BigInt &num_first, const BigInt& num_sec)
{
    return num_first + (-num_sec);
}

BigInt operator -(const BigInt &num_first, int32_t num_sec)
{
    BigInt tmp(std::to_string(num_sec));
    return num_first - tmp;
}

BigInt operator -(int32_t num_sec, const BigInt &num_first)
{
    BigInt tmp(std::to_string(num_sec));
    return tmp - num_first;
}

BigInt operator -(const BigInt& num)
{
    int sign = num.sign_;
    std::string new_str;
    if (sign != -1) new_str = "-";
    else new_str = "";
    for (std::size_t i = 0; i < num.size_; i++)
    {
        new_str += std::to_string(num[i]);
    }

    BigInt tmp(new_str);
    return tmp;
}

BigInt operator *(const BigInt &num_first, const BigInt& num_sec)
{
    
    std::size_t size_first = num_first.size_;
    std::size_t size_sec = num_sec.size_;
    BigInt result("0");
    for (std::size_t i = 0; i < size_sec; i++)
    {
        BigInt temp("0");
        // std::cout << i << "\n";
        uint32_t carry = 0;
        for (std::size_t j = 0; j < size_first; j++)
        {
            uint32_t mul = num_sec[size_sec - 1 - i] * num_first[size_first - 1 - j] + carry;
            carry = mul / 10;
            mul = mul % 10;
            BigInt b(std::to_string(mul) + std::string(i + j, '0'));
            temp = temp + b;
        }
        if (carry > 0)
        {
            temp = temp + BigInt(std::to_string(carry) + std::string(i + size_first, '0'));
        }
        result = result + temp;
    }
    if (num_first.sign_ != num_sec.sign_)
    {
        result = -result;
    }
    return result;
}

BigInt operator *(const BigInt &num_first, int32_t num_sec)
{
    BigInt tmp(std::to_string(num_sec));
    return num_first * tmp;
}

BigInt operator *(int32_t num_sec, const BigInt &num_first)
{
    BigInt tmp(std::to_string(num_sec));
    return num_first * tmp;
}

bool BigInt::operator >(const BigInt& num) const
{
    int num_sign = num.sign_;
    int curr_sign = this->sign_;
    if (curr_sign != num_sign)
    {
        return curr_sign > num_sign;
    }

    if (curr_sign != num_sign)
    {
        if (curr_sign == 1)
        {
            return curr_sign > num_sign;
        }
        else
        {
            return curr_sign < num_sign;
        }
    }

    for (int i = 0; i < curr_sign; i++)
    {
        if (this->digits_[i] != num[i])
        {
            if (curr_sign == 1)
            {
                return this->digits_[i] > num[i];
            }
            else
            {
                return this->digits_[i] < num[i];
            }
        }
    }
    return false;
}

bool BigInt::operator <(const BigInt& num) const
{
    return !(*this > num) && !(this == &num);
}

bool BigInt::operator <= (const BigInt& num) const
{
    return (*this < num) || (this == &num);
}

bool BigInt::operator >= (const BigInt& num) const
{
    return (*this > num) || (this == &num);
}

bool BigInt::operator == (const BigInt& num) const
{
    if (this->size_ != num.size_ || this->sign_ != num.sign_)
    {
        return false;
    }
    for (std::size_t i = 0; i < this->size_; i++)
    {
        if (this->digits_[i] != num[i])
        {
            return false;
        }
    }
    return true;
}

bool BigInt::operator != (const BigInt& num) const
{
    return !(*this == num);
}

BigInt::~BigInt()
{
    if (digits_) delete[] digits_;
}

std::size_t BigInt::GetLength() const
{
    return size_;
}

uint32_t& BigInt::operator [](std::size_t num)
{
    if (num >= size_) throw std::out_of_range("Index out of range");
    return digits_[num];
}

int BigInt::GetSign() const
{
    return sign_;
}

const uint32_t& BigInt::operator [](std::size_t num) const
{
    if (num >= size_) throw std::out_of_range("Index out of range");
    return digits_[num];
}
