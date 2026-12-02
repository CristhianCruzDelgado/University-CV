/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 1: big number representation
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 4/2/2025
 * File BigInteger.cc: implementation file.
 */

#include "BigInteger.h"

// Constructors:
BigInteger::BigInteger(int integer) {
  if (integer >= 0) {
    sign_bit_ = 0;
  } else {
    sign_bit_ = 1;
  }
  big_unsigned_ = BigUnsigned(abs(integer));
}

BigInteger::BigInteger(const unsigned char* array) {
  if (*array != '-') {  // positive string
    sign_bit_ = 0;
  } else {  // negative string
    sign_bit_ = 1;
    array++;
  }
  big_unsigned_ = BigUnsigned(array);
}

BigInteger::BigInteger(const BigUnsigned& big_unsigned) {
  big_unsigned_ = big_unsigned;
  sign_bit_ = 0;
}

BigInteger::BigInteger(const BigInteger& big_integer) {
  big_unsigned_ = big_integer.big_unsigned_;
  sign_bit_ = big_integer.sign_bit_;
}

const BigUnsigned& BigInteger::get_big_unsigned() const {
  return big_unsigned_;
}

// Overloads
// Assignment operator:
BigInteger& BigInteger::operator=(const BigInteger& other) {
  if (this != &other) {
    big_unsigned_ = other.big_unsigned_;
    sign_bit_ = other.sign_bit_;
  }
  return *this;
}

// Stream insertion and extraction operators:
std::istream& operator>>(std::istream& is, BigInteger& big_integer) {
  // std::string reserves the memory needed
  std::string digits;
  is >> digits;
  const unsigned char* kDigits =
      reinterpret_cast<const unsigned char*>(digits.c_str());
  big_integer = BigInteger(kDigits);
  return is;
}

std::ostream& operator<<(std::ostream& os, const BigInteger& big_integer) {
  if (big_integer.sign_bit_ == 1 && !(big_integer.big_unsigned_ == 0)) {
    os << "-";
  }
  os << big_integer.big_unsigned_;
  return os;
}

// Comparison operators:
bool BigInteger::operator==(const BigInteger& other) const {
  if (big_unsigned_ == other.big_unsigned_)
    if (sign_bit_ == other.sign_bit_) {
      return true;
    }
  return false;
}

bool operator<(const BigInteger& obj, const BigInteger& other) {
  // check the sign
  if (obj.sign_bit_ < other.sign_bit_) {
    return false;
  } else if (obj.sign_bit_ > other.sign_bit_) {
    return true;
  }
  return obj.big_unsigned_ < other.big_unsigned_;
}

// Increment and decrement operators:
BigInteger& BigInteger::operator++() {
  *this = *this + BigInteger(1);
  return *this;
}

BigInteger BigInteger::operator++(int) {
  BigInteger tmp = *this;
  ++(*this);
  return tmp;
}

BigInteger& BigInteger::operator--() {
  *this = *this - BigInteger(1);
  return *this;
}

BigInteger BigInteger::operator--(int) {
  BigInteger tmp = *this;
  --(*this);
  return tmp;
}

// Member arithmetic operators:
BigInteger BigInteger::operator+(const BigInteger& other) const {
  BigInteger result{};
  if (sign_bit_ == 0 && other.sign_bit_ == 0) {  // x + y
    result.big_unsigned_ = big_unsigned_ + other.big_unsigned_;
    result.sign_bit_ = 0;
  } else if (sign_bit_ == 1 && other.sign_bit_ == 1) {  // (-x) + (-y) ->
    result.big_unsigned_ = big_unsigned_ + other.big_unsigned_;  // -(x + y)
    result.sign_bit_ = 1;
  } else if (sign_bit_ == 1 && other.sign_bit_ == 0) {  // (-x) + y -> y - x
    BigInteger change_sign_this = *this;
    change_sign_this.sign_bit_ = 0;
    result = other - change_sign_this;
  } else if (sign_bit_ == 0 && other.sign_bit_ == 1) {  // x + (-y) -> x - y
    BigInteger change_sign_other = other;
    change_sign_other.sign_bit_ = 0;
    result = *this - change_sign_other;
  }
  return result;
}

BigInteger BigInteger::operator-(const BigInteger& other) const {
  if (*this == other) {
    return BigInteger();
  }
  BigInteger result{};
  if (sign_bit_ == 0 && other.sign_bit_ == 1) {  // x - (-y) -> x + y
    BigInteger change_sign_other = other;
    change_sign_other.sign_bit_ = 0;
    result = *this + change_sign_other;
  } else if (sign_bit_ == 1 && other.sign_bit_ == 0) {  // (-x) - y -> -(x + y)
    BigInteger change_sign_other = other;
    change_sign_other.sign_bit_ = 1;
    result = *this + change_sign_other;
  } else if (sign_bit_ == 1 && other.sign_bit_ == 1) {  // (-x) - (-y) -> y - x
    if (this->big_unsigned_ < other.big_unsigned_) {
      result = other.big_unsigned_ - this->big_unsigned_;
      result.sign_bit_ = 0;
    } else {
      result = this->big_unsigned_ - other.big_unsigned_;
      result.sign_bit_ = 1;
    }
  } else if (sign_bit_ == 0 && other.sign_bit_ == 0) {  // x - y
    if (other.big_unsigned_ < this->big_unsigned_) {
      result = this->big_unsigned_ - other.big_unsigned_;
      result.sign_bit_ = 0;
    } else {
      result = other.big_unsigned_ - this->big_unsigned_;
      result.sign_bit_ = 1;
    }
  }
  return result;
}

BigInteger BigInteger::operator*(const BigInteger& other) const {
  BigInteger result{};
  if (sign_bit_ == 0 && other.sign_bit_ == 0) {
    result.sign_bit_ = 0;
  } else if (sign_bit_ == 0 && other.sign_bit_ == 1) {
    result.sign_bit_ = 1;
  } else if (sign_bit_ == 1 && other.sign_bit_ == 0) {
    result.sign_bit_ = 1;
  } else if (sign_bit_ == 1 && other.sign_bit_ == 1) {
    result.sign_bit_ = 0;
  }
  result.big_unsigned_ = this->big_unsigned_ * other.big_unsigned_;
  return result;
}

BigInteger BigInteger::operator/(const BigInteger& other) const {
  BigInteger result{};
  if (sign_bit_ == 0 && other.sign_bit_ == 0) {
    result.sign_bit_ = 0;
  } else if (sign_bit_ == 0 && other.sign_bit_ == 1) {
    result.sign_bit_ = 1;
  } else if (sign_bit_ == 1 && other.sign_bit_ == 0) {
    result.sign_bit_ = 1;
  } else if (sign_bit_ == 1 && other.sign_bit_ == 1) {
    result.sign_bit_ = 0;
  }
  result.big_unsigned_ = this->big_unsigned_ / other.big_unsigned_;
  return result;
}

BigInteger BigInteger::operator%(const BigInteger& other) const {
  BigInteger result{};
  if (sign_bit_ == 0 && other.sign_bit_ == 0) {
    result.sign_bit_ = 0;
  } else if (sign_bit_ == 0 && other.sign_bit_ == 1) {
    result.sign_bit_ = 1;
  } else if (sign_bit_ == 1 && other.sign_bit_ == 0) {
    result.sign_bit_ = 1;
  } else if (sign_bit_ == 1 && other.sign_bit_ == 1) {
    result.sign_bit_ = 0;
  }
  result.big_unsigned_ = this->big_unsigned_ % other.big_unsigned_;
  return result;
}