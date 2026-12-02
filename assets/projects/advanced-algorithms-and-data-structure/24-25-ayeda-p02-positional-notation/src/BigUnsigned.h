/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 2: positional notation for big numbers
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 18/2/2025
 * File BigUnsigned.h: template implementation file.
 */

#ifndef BIGUNSIGNED_H_
#define BIGUNSIGNED_H_

#include <cctype>
#include <iostream>
#include <string>
#include <vector>

// Declaration

template <unsigned char Base>
class BigUnsigned;

template <unsigned char B>
std::istream& operator>>(std::istream&, BigUnsigned<B>&);
template <unsigned char B>
std::ostream& operator<<(std::ostream&, const BigUnsigned<B>&);

template <unsigned char B>
bool operator==(const BigUnsigned<B>&, const BigUnsigned<B>&);
template <unsigned char B>
bool operator==(const BigUnsigned<B>&, unsigned);
template <unsigned char B>
bool operator<(const BigUnsigned<B>&, const BigUnsigned<B>&);

template <unsigned char B>
BigUnsigned<B> operator+(const BigUnsigned<B>&, const BigUnsigned<B>&);
template <unsigned char B>
BigUnsigned<B> operator-(const BigUnsigned<B>&, const BigUnsigned<B>&);
template <unsigned char B>
BigUnsigned<B> operator*(const BigUnsigned<B>&, const BigUnsigned<B>&);
template <unsigned char B>
BigUnsigned<B> operator/(const BigUnsigned<B>&, const BigUnsigned<B>&);
template <unsigned char B>
BigUnsigned<B> operator%(const BigUnsigned<B>&, const BigUnsigned<B>&);

template <unsigned char Base>
class BigUnsigned {
 public:
  BigUnsigned(unsigned n = 0);
  BigUnsigned(const unsigned char*);
  BigUnsigned(const BigUnsigned<Base>&);

  BigUnsigned<Base>& operator=(const BigUnsigned<Base>&);

  friend std::istream& operator>> <>(std::istream&, BigUnsigned<Base>&);
  friend std::ostream& operator<< <>(std::ostream&, const BigUnsigned<Base>&);

  friend bool operator== <>(const BigUnsigned<Base>&, const BigUnsigned<Base>&);
  friend bool operator== <>(const BigUnsigned<Base>&, unsigned);
  friend bool operator< <>(const BigUnsigned<Base>&, const BigUnsigned<Base>&);

  BigUnsigned<Base>& operator++();
  BigUnsigned<Base> operator++(int);
  BigUnsigned<Base>& operator--();
  BigUnsigned<Base> operator--(int);

  friend BigUnsigned<Base> operator+ <>(const BigUnsigned<Base>&,  //
                                        const BigUnsigned<Base>&);
  friend BigUnsigned<Base> operator- <>(const BigUnsigned<Base>&,  //
                                        const BigUnsigned<Base>&);
  friend BigUnsigned<Base> operator* <>(const BigUnsigned<Base>&,  //
                                        const BigUnsigned<Base>&);
  friend BigUnsigned<Base> operator/ <>(const BigUnsigned<Base>&,  //
                                        const BigUnsigned<Base>&);
  friend BigUnsigned<Base> operator% <>(const BigUnsigned<Base>&,  //
                                        const BigUnsigned<Base>&);

 private:
  std::vector<unsigned char> big_unsigned_;
};

template <>
class BigUnsigned<2> {
 public:
  BigUnsigned(unsigned n = 0);
  BigUnsigned(const unsigned char*);
  BigUnsigned(const BigUnsigned<2>&);

  BigUnsigned<2>& operator=(const BigUnsigned<2>&);

  friend std::istream& operator>>(std::istream&, BigUnsigned<2>&);
  friend std::ostream& operator<<(std::ostream&, const BigUnsigned<2>&);

  friend bool operator==(const BigUnsigned<2>&, const BigUnsigned<2>&);
  friend bool operator==(const BigUnsigned<2>&, unsigned);
  friend bool operator<(const BigUnsigned<2>&, const BigUnsigned<2>&);

  BigUnsigned<2>& operator++();
  BigUnsigned<2> operator++(int);
  BigUnsigned<2>& operator--();
  BigUnsigned<2> operator--(int);

  friend BigUnsigned<2> operator+(const BigUnsigned<2>&, const BigUnsigned<2>&);
  friend BigUnsigned<2> operator-(const BigUnsigned<2>&, const BigUnsigned<2>&);
  friend BigUnsigned<2> operator*(const BigUnsigned<2>&, const BigUnsigned<2>&);
  friend BigUnsigned<2> operator/(const BigUnsigned<2>&, const BigUnsigned<2>&);
  friend BigUnsigned<2> operator%(const BigUnsigned<2>&, const BigUnsigned<2>&);

 private:
  std::vector<bool> binary_;
};

// Constructors
template <unsigned char Base>
BigUnsigned<Base>::BigUnsigned(unsigned nosigned) {
  if (nosigned == 0) {
    big_unsigned_.resize(1, 0);
  }
  while (nosigned > 0) {
    big_unsigned_.push_back(nosigned % Base);
    nosigned /= Base;
  }
}

template <unsigned char Base>
BigUnsigned<Base>::BigUnsigned(const unsigned char* array) {
  // check it is not empty; skip leading zeros
  // until a valid digit appears, and build 0 if there is none
  if (*array == '\0') {
    big_unsigned_.resize(1, 0);
  }
  while (*array == '0') {
    array++;
    if (*array == '\0') {
      big_unsigned_.resize(1, 0);
    }
  }
  while (*array != '\0') {
    // a value the base cannot represent builds the number 0
    if (!std::isdigit(*array) && (Base <= 10)) {
      big_unsigned_.resize(1, 0);
      return;
    } else if (std::isdigit(*array) && (*array - '0' >= Base)) {
      big_unsigned_.resize(1, 0);
      return;
    } else if (!std::isdigit(*array) && !(*array >= 'A' && *array <= 'F')) {
      big_unsigned_.resize(1, 0);
      return;
    } else if (!std::isdigit(*array) && (*array - 'A' + 10) >= Base) {
      big_unsigned_.resize(1, 0);
      return;
    }
    // take the value of the digit
    unsigned char value;
    if (std::isdigit(*array)) {
      value = *array - '0';
    } else {
      value = *array - 'A' + 10;
    }
    // add from the first digit to the last
    big_unsigned_.insert(big_unsigned_.begin(), value);
    array++;
  }
}

// Copy:
template <unsigned char Base>
BigUnsigned<Base>::BigUnsigned(const BigUnsigned<Base>& other) {
  big_unsigned_ = other.big_unsigned_;
}

// Overloads
// Assignment operator:
template <unsigned char Base>
BigUnsigned<Base>& BigUnsigned<Base>::operator=(
    const BigUnsigned<Base>& other) {
  if (this != &other) {
    big_unsigned_ = other.big_unsigned_;
  }
  return *this;
}

// Stream extraction and insertion operators:
template <unsigned char Base>
std::istream& operator>>(std::istream& is, BigUnsigned<Base>& big_unsigned) {
  // std::string reserves the memory needed
  std::string symbols;
  is >> symbols;
  const unsigned char* kSymbols =
      reinterpret_cast<const unsigned char*>(symbols.c_str());
  big_unsigned = BigUnsigned<Base>(kSymbols);
  return is;
}

template <unsigned char Base>
std::ostream& operator<<(std::ostream& os,
                         const BigUnsigned<Base>& big_unsigned) {
  for (size_t i = big_unsigned.big_unsigned_.size(); 0 < i; i--) {
    unsigned char symbol, value = big_unsigned.big_unsigned_[i - 1];
    if (value < 10) {
      symbol = value + '0';
    } else {
      symbol = value + 'A' - 10;
    }
    os << symbol;
  }
  return os;
}

// Comparison operators:
template <unsigned char Base>
bool operator==(const BigUnsigned<Base>& obj, const BigUnsigned<Base>& other) {
  return obj.big_unsigned_ == other.big_unsigned_;
}

template <unsigned char Base>
bool operator==(const BigUnsigned<Base>& obj, unsigned nosigned) {
  return obj == BigUnsigned<Base>(nosigned);
}

template <unsigned char Base>
bool operator<(const BigUnsigned<Base>& obj, const BigUnsigned<Base>& other) {
  // compare the vector sizes, or whether both are the same number
  if (obj.big_unsigned_.size() != other.big_unsigned_.size()) {
    return obj.big_unsigned_.size() < other.big_unsigned_.size();
  }
  if (obj == other) {
    return false;
  }
  // compare the digits
  for (size_t i = obj.big_unsigned_.size(); 0 < i; i--) {
    if (obj.big_unsigned_[i - 1] != other.big_unsigned_[i - 1]) {
      return obj.big_unsigned_[i - 1] < other.big_unsigned_[i - 1];
    }
  }
  return false;
}

// Increment and decrement operators:
template <unsigned char Base>
BigUnsigned<Base>& BigUnsigned<Base>::operator++() {
  BigUnsigned<Base> increment = BigUnsigned<Base>(1);
  *this = *this + increment;
  return *this;
}

template <unsigned char Base>
BigUnsigned<Base> BigUnsigned<Base>::operator++(int) {
  BigUnsigned<Base> increment = BigUnsigned<Base>(1), tmp = *this;
  *this = *this + increment;
  return tmp;
}

template <unsigned char Base>
BigUnsigned<Base>& BigUnsigned<Base>::operator--() {
  BigUnsigned<Base> decrement = BigUnsigned<Base>(1);
  *this = *this - decrement;
  return *this;
}

template <unsigned char Base>
BigUnsigned<Base> BigUnsigned<Base>::operator--(int) {
  BigUnsigned<Base> decrement = BigUnsigned<Base>(1), tmp = *this;
  *this = *this - decrement;
  return tmp;
}

// Member arithmetic operators:
template <unsigned char Base>
BigUnsigned<Base> operator+(const BigUnsigned<Base>& obj,
                            const BigUnsigned<Base>& other) {
  // adding 0 changes nothing
  if (obj == 0) {
    return other;
  } else if (other == 0) {
    return obj;
  }
  // size of the number the addition yields
  size_t max_size = (obj.big_unsigned_.size() < other.big_unsigned_.size())
                        ? other.big_unsigned_.size()
                        : obj.big_unsigned_.size();
  BigUnsigned<Base> result{};
  result.big_unsigned_.resize(max_size, 0);
  unsigned char value1, value2, carry = 0, sum = 0;
  for (size_t i = 0; i < max_size; i++) {
    // past the end of the shorter number, add 0
    value1 = (i < obj.big_unsigned_.size()) ? obj.big_unsigned_[i] : 0;
    value2 = (i < other.big_unsigned_.size()) ? other.big_unsigned_[i] : 0;
    sum = value1 + value2 + carry;
    if (sum >= Base) {
      result.big_unsigned_[i] = sum % Base;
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

template <unsigned char Base>
BigUnsigned<Base> operator-(const BigUnsigned<Base>& obj,
                            const BigUnsigned<Base>& other) {
  // the greater number must be the minuend, and if both are equal the result is
  // 0
  if (obj < other || obj == other) {
    return BigUnsigned<Base>();
  }
  // size of the number the subtraction yields
  size_t max_size = obj.big_unsigned_.size();
  BigUnsigned<Base> result{};
  result.big_unsigned_.resize(max_size, 0);
  unsigned char value1, value2, borrow = 0;
  for (size_t i = 0; i < max_size; i++) {
    value1 = obj.big_unsigned_[i];
    // past the end of the shorter number, subtract 0
    value2 = i < (other.big_unsigned_.size()) ? other.big_unsigned_[i] : 0;
    // subtract without producing negative digits
    if (value1 < value2 + borrow) {
      result.big_unsigned_[i] = value1 + Base - borrow - value2;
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

template <unsigned char Base>
BigUnsigned<Base> operator*(const BigUnsigned<Base>& obj,
                            const BigUnsigned<Base>& other) {
  // if either number is 0 the result is 0, and if the numbers
  // are 1 there is nothing to multiply
  if (obj == 0 || other == 0) {
    return BigUnsigned<Base>();
  } else if (obj == 1) {
    return other;
  } else if (other == 1) {
    return obj;
  }
  BigUnsigned<Base> result{};
  for (BigUnsigned<Base> i = BigUnsigned<Base>(0u); i < other; i++) {
    result = result + obj;
  }
  return result;
}

template <unsigned char Base>
BigUnsigned<Base> operator/(const BigUnsigned<Base>& obj,
                            const BigUnsigned<Base>& other) {
  // the greater number must be the dividend, and the divisor cannot be
  // 0, and if it is 1 there is nothing to divide
  if (obj < other || other == 0) {
    return BigUnsigned<Base>();
  } else if (other == 1) {
    return obj;
  }
  BigUnsigned<Base> result{}, dividend = obj;
  while (other < dividend || other == dividend) {
    dividend = dividend - other;
    result++;
  }
  return result;
}

template <unsigned char Base>
BigUnsigned<Base> operator%(const BigUnsigned<Base>& obj,
                            const BigUnsigned<Base>& other) {
  // the greater number must be the dividend; if both are equal there is nothing to reduce,
  // the divisor cannot be 0; if it is 1 there is nothing to reduce
  if (obj < other) {
    return obj;
  } else if (obj == other || other == 0 || other == 1) {
    return BigUnsigned<Base>();
  }
  BigUnsigned<Base> result{}, dividend = obj;
  while (other < dividend || other == dividend) {
    dividend = dividend - other;
  }
  result = dividend;
  return result;
}

// Class BigUnsigned<2> ///////////////////////////////////////////////////////

// Constructors
BigUnsigned<2>::BigUnsigned(unsigned nosigned) {
  if (nosigned == 0) {
    binary_.resize(1, false);
    return;
  }
  while (nosigned > 0) {
    binary_.push_back(nosigned % 2);
    nosigned /= 2;
  }
}

BigUnsigned<2>::BigUnsigned(const unsigned char* array) {
  // check it is not empty; skip leading zeros
  // until a valid digit appears, and build 0 if there is none
  if (!array) {
    binary_.resize(1, false);
    return;
  }
  while (*array == '0') {
    array++;
    if (*array == '\0') {
      binary_.resize(1, false);
      return;
    }
  }
  while (*array != '\0') {
    // a value the base cannot represent builds the number 0
    if (*array != '0' && *array != '1') {
      binary_.resize(1, false);
      return;
    }
    bool value = *array - '0';
    binary_.insert(binary_.begin(), value);
    array++;
  }
}

// Copy:
BigUnsigned<2>::BigUnsigned(const BigUnsigned<2>& other) {
  binary_ = other.binary_;
}

// Overloads
// Assignment operator:
BigUnsigned<2>& BigUnsigned<2>::operator=(const BigUnsigned<2>& other) {
  if (this != &other) {
    binary_ = other.binary_;
  }
  return *this;
}

// Stream extraction and insertion operators:
std::istream& operator>>(std::istream& is, BigUnsigned<2>& big_unsigned) {
  // std::string reserves the memory needed
  std::string symbols;
  is >> symbols;
  const unsigned char* kSymbols =
      reinterpret_cast<const unsigned char*>(symbols.c_str());
  big_unsigned = BigUnsigned<2>(kSymbols);
  return is;
}

std::ostream& operator<<(std::ostream& os, const BigUnsigned<2>& big_unsigned) {
  for (size_t i = big_unsigned.binary_.size(); 0 < i; i--) {
    unsigned char symbol = big_unsigned.binary_[i - 1] + '0';
    os << symbol;
  }
  return os;
}

// Comparison operators:
bool operator==(const BigUnsigned<2>& obj, const BigUnsigned<2>& other) {
  return obj.binary_ == other.binary_;
}

bool operator==(const BigUnsigned<2>& obj, unsigned nosigned) {
  return obj == BigUnsigned<2>(nosigned);
}

bool operator<(const BigUnsigned<2>& obj, const BigUnsigned<2>& other) {
  // compare the vector sizes, or whether both are the same number
  if (obj.binary_.size() != other.binary_.size()) {
    return obj.binary_.size() < other.binary_.size();
  }
  if (obj == other) {
    return false;
  }
  // compare the digits
  for (size_t i = obj.binary_.size(); 0 < i; i--) {
    if (obj.binary_[i - 1] != other.binary_[i - 1]) {
      return obj.binary_[i - 1] < other.binary_[i - 1];
    }
  }
  return false;
}

// Increment and decrement operators:
BigUnsigned<2>& BigUnsigned<2>::operator++() {
  BigUnsigned<2> increment = BigUnsigned<2>(1);
  *this = *this + increment;
  return *this;
}

BigUnsigned<2> BigUnsigned<2>::operator++(int) {
  BigUnsigned<2> increment = BigUnsigned<2>(1), tmp = *this;
  *this = *this + increment;
  return tmp;
}

BigUnsigned<2>& BigUnsigned<2>::operator--() {
  BigUnsigned<2> decrement = BigUnsigned<2>(1);
  *this = *this - decrement;
  return *this;
}

BigUnsigned<2> BigUnsigned<2>::operator--(int) {
  BigUnsigned<2> decrement = BigUnsigned<2>(1), tmp = *this;
  *this = *this - decrement;
  return tmp;
}

// Member arithmetic operators:
BigUnsigned<2> operator+(const BigUnsigned<2>& obj,
                         const BigUnsigned<2>& other) {
  // adding 0 changes nothing
  if (obj == 0) {
    return other;
  } else if (other == 0) {
    return obj;
  }
  // size of the number the addition yields
  size_t max_size = (obj.binary_.size() < other.binary_.size())
                        ? other.binary_.size()
                        : obj.binary_.size();
  BigUnsigned<2> result{};
  result.binary_.resize(max_size, false);
  bool value1, value2, carry = false;
  for (size_t i = 0; i < max_size; i++) {
    // past the end of the shorter number, add 0
    value1 = (i < obj.binary_.size()) ? obj.binary_[i] : 0;
    value2 = (i < other.binary_.size()) ? other.binary_[i] : 0;
    result.binary_[i] = value1 ^ value2 ^ carry;
    carry = ((value1 && value2) || (carry && (value1 || value2)));
  }
  if (carry) {
    result.binary_.push_back(carry);
  }
  return result;
}

BigUnsigned<2> operator-(const BigUnsigned<2>& obj,
                         const BigUnsigned<2>& other) {
  // the greater number must be the minuend, and if both are equal the result is
  // 0
  if (obj < other || obj == other) {
    return BigUnsigned<2>();
  }
  // size of the number the subtraction yields
  size_t max_size = obj.binary_.size();
  BigUnsigned<2> result{};
  result.binary_.resize(max_size, false);
  bool value1, value2, borrow = false;
  for (size_t i = 0; i < max_size; i++) {
    value1 = obj.binary_[i];
    // past the end of the shorter number, subtract 0
    value2 = i < (other.binary_.size()) ? other.binary_[i] : 0;
    result.binary_[i] = value1 ^ value2 ^ borrow;
    borrow = (!value1 && value2) || (!value1 && borrow) || (value2 && borrow);
  }
  // Drop leading zeros until a valid digit appears
  if (result.binary_.empty()) {
    return result;
  }
  for (size_t i = result.binary_.size(); 0 < i; i--) {
    if (result.binary_[i - 1] == 0) {
      result.binary_.pop_back();
    } else {
      break;
    }
  }
  return result;
}

BigUnsigned<2> operator*(const BigUnsigned<2>& obj,
                         const BigUnsigned<2>& other) {
  // if either number is 0 the result is 0, and if the numbers
  // are 1 there is nothing to multiply
  if (obj == 0 || other == 0) {
    return BigUnsigned<2>();
  } else if (obj == 1) {
    return other;
  } else if (other == 1) {
    return obj;
  }
  BigUnsigned<2> result{};
  for (BigUnsigned<2> i = BigUnsigned<2>(0u); i < other; i++) {
    result = result + obj;
  }
  return result;
}

BigUnsigned<2> operator/(const BigUnsigned<2>& obj,
                         const BigUnsigned<2>& other) {
  // the greater number must be the dividend, and the divisor cannot be
  // 0, and if it is 1 there is nothing to divide
  if (obj < other || other == 0) {
    return BigUnsigned<2>();
  } else if (other == 1) {
    return obj;
  }
  BigUnsigned<2> result{}, dividend = obj;
  while (other < dividend || other == dividend) {
    dividend = dividend - other;
    result++;
  }
  return result;
}

BigUnsigned<2> operator%(const BigUnsigned<2>& obj,
                         const BigUnsigned<2>& other) {
  // the greater number must be the dividend; if both are equal there is nothing to reduce,
  // the divisor cannot be 0; if it is 1 there is nothing to reduce
  if (obj < other) {
    return obj;
  } else if (obj == other || other == 0 || other == 1) {
    return BigUnsigned<2>();
  }
  BigUnsigned<2> result{}, dividend = obj;
  while (other < dividend || other == dividend) {
    dividend = dividend - other;
  }
  result = dividend;
  return result;
}

#endif