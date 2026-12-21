/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 1: big number representation
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 4/2/2025
 * File BigUnsigned.cc: implementation file.
 */

#include "BigUnsigned.h"

// Constructors
BigUnsigned::BigUnsigned(unsigned nosigned) {
  // a value of 0 builds the number 0
  if (nosigned == 0) {
    big_unsigned_.resize(1, 0);
  }
  while (nosigned > 0) {
    // add the digit value, from the last digit to the first
    unsigned char value(nosigned % 10);
    big_unsigned_.push_back(value);
    nosigned /= 10;  // continue with the number without its last digit
  }
}

BigUnsigned::BigUnsigned(const unsigned char* array) {
  // skip leading zeros until finding
  // valid digits, and build 0 if there are none
  while (*array == '0') {
    array++;
    if (*array == '\0') {
      big_unsigned_.resize(1, 0);
    }
  }
  while (*array != '\0') {
    if (!std::isdigit(*array)) {
      big_unsigned_.resize(1, 0);
      break;
    }
    // take the value of the digit
    unsigned char value(*array - '0');
    // add from the first digit to the last
    big_unsigned_.insert(big_unsigned_.begin(), value);
    array++;
  }
}

BigUnsigned::BigUnsigned(const BigUnsigned& big_unsigned) {
  big_unsigned_ = big_unsigned.big_unsigned_;
}

const std::vector<unsigned char>& BigUnsigned::get_big_unsigned() const {
  return big_unsigned_;
}

// Overloads
// Assignment operator:
BigUnsigned& BigUnsigned::operator=(const BigUnsigned& other) {
  if (this != &other) {
    big_unsigned_ = other.big_unsigned_;
  }
  return *this;
}

// Stream insertion and extraction operators:
std::istream& operator>>(std::istream& is, BigUnsigned& big_unsigned) {
  // std::string reserves the memory needed
  std::string digits;
  is >> digits;
  const unsigned char* kDigits =
      reinterpret_cast<const unsigned char*>(digits.c_str());
  big_unsigned = BigUnsigned(kDigits);
  return is;
}

std::ostream& operator<<(std::ostream& os, const BigUnsigned& big_unsigned) {
  // read from the last digit to the first
  for (size_t i = big_unsigned.big_unsigned_.size(); 0 < i; i--) {
    unsigned char value = big_unsigned.big_unsigned_[i - 1];
    unsigned char digit(value + '0');
    os << digit;
  }
  return os;
}

// Comparison operators:
bool BigUnsigned::operator==(const BigUnsigned& other) const {
  return big_unsigned_ == other.big_unsigned_;
}

bool BigUnsigned::operator==(unsigned nosigned) const {
  if (*this == BigUnsigned(nosigned)) {
    return true;
  }
  return false;
}

bool operator<(const BigUnsigned& obj, const BigUnsigned& other) {
  // compare the vector sizes, or whether both are the same number
  if (obj.big_unsigned_.size() < other.big_unsigned_.size()) {
    return true;
  } else if (obj.big_unsigned_.size() > other.big_unsigned_.size()) {
    return false;
  }
  if (obj == other) {
    return false;
  }
  // compare the digits
  for (size_t i = obj.big_unsigned_.size(); 0 < i; i--) {
    if (obj.big_unsigned_[i - 1] < other.big_unsigned_[i - 1]) {
      return true;
    } else if (obj.big_unsigned_[i - 1] > other.big_unsigned_[i - 1]) {
      return false;
    }
  }
  return false;
}

// Increment and decrement operators:
BigUnsigned& BigUnsigned::operator++() {
  BigUnsigned increment = BigUnsigned(1);
  *this = *this + increment;
  return *this;
}

BigUnsigned BigUnsigned::operator++(int) {
  BigUnsigned increment = BigUnsigned(1), tmp = *this;
  *this = *this + increment;
  return tmp;
}

BigUnsigned& BigUnsigned::operator--() {
  BigUnsigned decrement = BigUnsigned(1);
  *this = *this - decrement;
  return *this;
}

BigUnsigned BigUnsigned::operator--(int) {
  BigUnsigned decrement = BigUnsigned(1), tmp = *this;
  *this = *this - decrement;
  return tmp;
}

// Member arithmetic operators:
BigUnsigned BigUnsigned::operator+(const BigUnsigned& other) const {
  BigUnsigned result{};
  size_t max_size{};
  big_unsigned_.size() < other.big_unsigned_.size()
      ? max_size = other.big_unsigned_.size()
      : max_size = big_unsigned_.size();
  // size of the number the addition yields
  result.big_unsigned_.resize(max_size, 0);
  unsigned char carry = 0;
  for (size_t i = 0; i < max_size; i++) {
    unsigned char value1, value2;
    // past the end of the shorter number, add 0
    i < big_unsigned_.size() ? value1 = big_unsigned_[i] : value1 = 0;
    i < other.big_unsigned_.size() ? value2 = other.big_unsigned_[i]
                                   : value2 = 0;
    unsigned char sum = value1 + value2 + carry;
    if (sum > 9) {
      result.big_unsigned_[i] = sum % 10;
      carry = 1;
    } else {
      result.big_unsigned_[i] = sum;
      carry = 0;
    }
  }
  if (carry == 1) {
    result.big_unsigned_.push_back(carry);
  }
  return result;
}

BigUnsigned BigUnsigned::operator-(const BigUnsigned& other) const {
  // the greater number must be the minuend, and if both are equal the result is
  // 0
  if (*this < other) {
    return BigUnsigned();
  } else if (*this == other) {
    return BigUnsigned();
  }
  BigUnsigned result{};
  size_t max_size = big_unsigned_.size();
  result.big_unsigned_.resize(max_size, 0);
  unsigned char borrow = 0;
  for (size_t i = 0; i < max_size; i++) {
    unsigned char value1, value2;
    value1 = big_unsigned_[i];
    // past the end of the shorter number, subtract 0
    i < other.big_unsigned_.size() ? value2 = other.big_unsigned_[i]
                                   : value2 = 0;
    // subtract without producing negative digits
    if (value1 < value2 + borrow) {
      result.big_unsigned_[i] = value1 + 10 - borrow - value2;
      borrow = 1;
    } else {
      result.big_unsigned_[i] = value1 - borrow - value2;
      borrow = 0;
    }
  }
  // Drop leading zeros until a valid digit appears
  for (size_t i = result.big_unsigned_.size(); 0 < i; i--) {
    if (result.big_unsigned_[i - 1] == 0) {
      result.big_unsigned_.pop_back();
    } else {
      break;
    }
  }
  return result;
}

BigUnsigned BigUnsigned::operator*(const BigUnsigned& other) const {
  unsigned position = 1;
  unsigned multiplier = 0;
  // get the value of other
  for (size_t i = 0; i < other.big_unsigned_.size(); i++) {
    multiplier += other.big_unsigned_[i] * position;
    position *= 10;
  }
  // add "multiplier times"
  BigUnsigned result{};
  for (unsigned i = 0; i < multiplier; i++) {
    result = result + *this;
  }
  return result;
}

BigUnsigned BigUnsigned::operator/(const BigUnsigned& other) const {
  // the greater number must be the dividend, and the divisor cannot be
  // 0
  if (*this < other || other == 0) {
    return BigUnsigned();
  }
  unsigned quotient = 0;
  BigUnsigned dividend = *this;
  // subtract "quotient times"
  while (other < dividend || other == dividend) {
    dividend = dividend - other;
    quotient++;
  }
  return BigUnsigned(quotient);
}

BigUnsigned BigUnsigned::operator%(const BigUnsigned& other) const {
  // the greater number must be the dividend, and the divisor cannot be
  // 0
  if (*this < other || other == 0) {
    return BigUnsigned();
  }
  BigUnsigned dividend = *this;
  // after subtracting "quotient times", dividend holds the remainder
  while (other < dividend || other == dividend) {
    dividend = dividend - other;
  }
  return BigUnsigned(dividend);
}
