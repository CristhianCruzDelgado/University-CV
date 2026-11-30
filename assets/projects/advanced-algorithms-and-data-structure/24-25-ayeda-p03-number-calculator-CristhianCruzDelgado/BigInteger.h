/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 3: big number calculator
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 11/3/2025
 * File BigInteger.h: template implementation file.
 */

#ifndef BIGINTEGER_H_
#define BIGINTEGER_H_

#include <cmath>
#include <utility>

#include "BigNumber.h"
#include "BigUnsigned.h"

template <unsigned char Base>
class BigInteger;

template <unsigned char B>
std::istream& operator>>(std::istream&, BigInteger<B>&);
template <unsigned char B>
std::ostream& operator<<(std::ostream&, const BigInteger<B>&);

template <unsigned char B>
bool operator==(const BigInteger<B>&, const BigInteger<B>&);
template <unsigned char B>
bool operator<(const BigInteger<B>&, const BigInteger<B>&);

template <unsigned char B>
BigInteger<B> operator+(const BigInteger<B>&, const BigInteger<B>&);
template <unsigned char B>
BigInteger<B> operator-(const BigInteger<B>&, const BigInteger<B>&);
template <unsigned char B>
BigInteger<B> operator*(const BigInteger<B>&, const BigInteger<B>&);
template <unsigned char B>
BigInteger<B> operator/(const BigInteger<B>&, const BigInteger<B>&);
template <unsigned char B>
BigInteger<B> operator%(const BigInteger<B>&, const BigInteger<B>&);

template <unsigned char B>
BigInteger<B> gcd(const BigInteger<B>&, const BigInteger<B>&);

template <unsigned char Base>
class BigInteger : public BigNumber<Base> {
 public:
  BigInteger(int n = 0);
  BigInteger(const unsigned char*);
  BigInteger(const BigUnsigned<Base>&, bool s = 0);
  BigInteger(const BigInteger<Base>&);

  operator BigUnsigned<Base>() const;
  operator BigInteger<Base>() const;
  operator BigRational<Base>() const;

  BigInteger<Base>& operator=(const BigInteger<Base>&);

  friend std::istream& operator>> <>(std::istream&, BigInteger<Base>&);
  friend std::ostream& operator<< <>(std::ostream&, const BigInteger<Base>&);

  friend bool operator== <>(const BigInteger<Base>&, const BigInteger<Base>&);
  friend bool operator< <>(const BigInteger<Base>&, const BigInteger<Base>&);

  BigInteger<Base>& operator++();
  BigInteger<Base> operator++(int);
  BigInteger<Base>& operator--();
  BigInteger<Base> operator--(int);

  friend BigInteger<Base> operator+ <>(const BigInteger<Base>&,  //
                                       const BigInteger<Base>&);
  friend BigInteger<Base> operator- <>(const BigInteger<Base>&,  //
                                       const BigInteger<Base>&);
  friend BigInteger<Base> operator* <>(const BigInteger<Base>&,  //
                                       const BigInteger<Base>&);
  friend BigInteger<Base> operator/ <>(const BigInteger<Base>&,  //
                                       const BigInteger<Base>&);
  friend BigInteger<Base> operator% <>(const BigInteger<Base>&,  //
                                       const BigInteger<Base>&);

  BigNumber<Base>& add(const BigNumber<Base>&) const;
  BigNumber<Base>& subtract(const BigNumber<Base>&) const;
  BigNumber<Base>& multiply(const BigNumber<Base>&) const;
  BigNumber<Base>& divide(const BigNumber<Base>&) const;

  friend BigInteger<Base> gcd<>(const BigInteger<Base>&,
                                const BigInteger<Base>&);

  const BigUnsigned<Base>& get_big_unsigned_() const;
  const bool get_sign_() const;

 protected:
  std::istream& read(std::istream&);
  std::ostream& write(std::ostream&) const;

 private:
  BigUnsigned<Base> big_unsigned_;
  bool sign_;
};

// Constructors:
template <unsigned char Base>
BigInteger<Base>::BigInteger(int integer) {
  big_unsigned_ = BigUnsigned<Base>(abs(integer));
  sign_ = (integer < 0);
}

template <unsigned char Base>
BigInteger<Base>::BigInteger(const unsigned char* array) {
  if (*array != '-') {
    sign_ = false;
  } else {
    sign_ = true;
    array++;
  }
  big_unsigned_ = BigUnsigned<Base>(array);
}

template <unsigned char Base>
BigInteger<Base>::BigInteger(const BigUnsigned<Base>& big_unsigned, bool sign) {
  big_unsigned_ = big_unsigned;
  sign_ = sign;
}

// Copy:
template <unsigned char Base>
BigInteger<Base>::BigInteger(const BigInteger<Base>& other) {
  big_unsigned_ = other.big_unsigned_;
  sign_ = other.sign_;
}

// Type conversion
template <unsigned char Base>
BigInteger<Base>::operator BigUnsigned<Base>() const {
  return big_unsigned_;
}

template <unsigned char Base>
BigInteger<Base>::operator BigInteger<Base>() const {
  return *this;
}

template <unsigned char Base>
BigInteger<Base>::operator BigRational<Base>() const {
  return BigRational<Base>(*this);
}

// Overloads
// Assignment operator:
template <unsigned char Base>
BigInteger<Base>& BigInteger<Base>::operator=(const BigInteger<Base>& other) {
  if (this != &other) {
    big_unsigned_ = other.big_unsigned_;
    sign_ = other.sign_;
  }
  return *this;
}

// Stream extraction and insertion operators:
template <unsigned char Base>
std::istream& BigInteger<Base>::read(std::istream& is) {
  is >> *this;
  return is;
}

template <unsigned char Base>
std::ostream& BigInteger<Base>::write(std::ostream& os) const {
  os << *this;
  return os;
}

template <unsigned char Base>
std::istream& operator>>(std::istream& is, BigInteger<Base>& big_integer) {
  // std::string reserves the memory needed
  std::string symbols;
  is >> symbols;
  const unsigned char* kSymbols =
      reinterpret_cast<const unsigned char*>(symbols.c_str());
  big_integer = BigInteger<Base>(kSymbols);
  return is;
}

template <unsigned char Base>
std::ostream& operator<<(std::ostream& os,
                         const BigInteger<Base>& big_integer) {
  if (big_integer.sign_ && !(big_integer.big_unsigned_ == 0)) {
    os << "-";
  }
  os << big_integer.big_unsigned_;
  return os;
}

// Comparison operators:
template <unsigned char Base>
bool operator==(const BigInteger<Base>& obj, const BigInteger<Base>& other) {
  return (obj.big_unsigned_ == other.big_unsigned_) &&
         (obj.sign_ == other.sign_);
}

template <unsigned char Base>
bool operator<(const BigInteger<Base>& obj, const BigInteger<Base>& other) {
  // check the sign
  if (!obj.sign_ && !other.sign_) {
    return obj.big_unsigned_ < other.big_unsigned_;
  } else if (!obj.sign_ && other.sign_) {
    return false;
  } else if (obj.sign_ && !other.sign_) {
    return true;
  } else {
    return other.big_unsigned_ < obj.big_unsigned_;
  }
}

// Increment and decrement operators:
template <unsigned char Base>
BigInteger<Base>& BigInteger<Base>::operator++() {
  *this = *this + BigInteger<Base>(1);
  return *this;
}

template <unsigned char Base>
BigInteger<Base> BigInteger<Base>::operator++(int) {
  BigInteger<Base> tmp = *this;
  ++(*this);
  return tmp;
}

template <unsigned char Base>
BigInteger<Base>& BigInteger<Base>::operator--() {
  *this = *this - BigInteger<Base>(1);
  return *this;
}

template <unsigned char Base>
BigInteger<Base> BigInteger<Base>::operator--(int) {
  BigInteger<Base> tmp = *this;
  --(*this);
  return tmp;
}

// Global arithmetic operators:
template <unsigned char Base>
BigInteger<Base> operator+(const BigInteger<Base>& obj,
                           const BigInteger<Base>& other) {
  BigInteger<Base> result{};
  if (!obj.sign_ && !other.sign_) {  // x + y
    result.big_unsigned_ = obj.big_unsigned_ + other.big_unsigned_;
    result.sign_ = false;
  } else if (!obj.sign_ && other.sign_) {  // x + (-y) -> x - (+y)
    BigInteger<Base> new_other = other;
    new_other.sign_ = false;
    result = obj - new_other;
  } else if (obj.sign_ && !other.sign_) {  // (-x) + y -> y - (+x)
    BigInteger<Base> new_obj = obj;
    new_obj.sign_ = false;
    result = other - new_obj;
  } else {  // (-x) + (-y) -> -( (+x) + (+y) )
    result.big_unsigned_ = obj.big_unsigned_ + other.big_unsigned_;
    result.sign_ = true;
  }
  return result;
}

template <unsigned char Base>
BigInteger<Base> operator-(const BigInteger<Base>& obj,
                           const BigInteger<Base>& other) {
  BigInteger<Base> result{};
  if (!obj.sign_ && !other.sign_) {                 // x - y
    if (other.big_unsigned_ < obj.big_unsigned_) {  // x - y = z
      result.big_unsigned_ = obj.big_unsigned_ - other.big_unsigned_;
      result.sign_ = false;
    } else {  // y - x = -z
      result.big_unsigned_ = other.big_unsigned_ - obj.big_unsigned_;
      result.sign_ = true;
    }
  } else if (!obj.sign_ && other.sign_) {  // x - (-y) -> x + (+y)
    BigInteger<Base> new_other = other;
    new_other.sign_ = false;
    result = obj + new_other;
  } else if (obj.sign_ && !other.sign_) {  // (-x) - y -> - ( (+x) + y )
    result.big_unsigned_ = obj.big_unsigned_ + other.big_unsigned_;
    result.sign_ = true;
  } else {  // (-x) - (-y) -> (+y) - (+x)
    if (obj.big_unsigned_ < other.big_unsigned_) {  // y - x = z
      result.big_unsigned_ = other.big_unsigned_ - obj.big_unsigned_;
      result.sign_ = false;
    } else {  // x - y = -z
      result.big_unsigned_ = obj.big_unsigned_ - other.big_unsigned_;
      result.sign_ = true;
    }
  }
  return result;
}

template <unsigned char Base>
BigInteger<Base> operator*(const BigInteger<Base>& obj,
                           const BigInteger<Base>& other) {
  BigInteger<Base> result{};
  result.big_unsigned_ = obj.big_unsigned_ * other.big_unsigned_;
  result.sign_ = (obj.sign_ != other.sign_);
  return result;
}

template <unsigned char Base>
BigInteger<Base> operator/(const BigInteger<Base>& obj,
                           const BigInteger<Base>& other) {
  BigInteger<Base> result{};
  result.big_unsigned_ = obj.big_unsigned_ / other.big_unsigned_;
  result.sign_ = (obj.sign_ != other.sign_);
  return result;
}

template <unsigned char Base>
BigInteger<Base> operator%(const BigInteger<Base>& obj,
                           const BigInteger<Base>& other) {
  BigInteger<Base> result{};
  result.big_unsigned_ = obj.big_unsigned_ % other.big_unsigned_;
  result.sign_ = false;
  return result;
}

// Methods
// Compute gcd:
template <unsigned char Base>
BigInteger<Base> gcd(const BigInteger<Base>& obj,
                     const BigInteger<Base>& other) {
  BigUnsigned<Base> tmp, a = obj.big_unsigned_, b = other.big_unsigned_;
  if (a < b) {
    std::swap(a, b);
  }
  while (!(b == 0)) {
    tmp = b;
    b = a % b;
    a = tmp;
  }
  return BigInteger<Base>(a);
}

// Getters:
template <unsigned char Base>
const BigUnsigned<Base>& BigInteger<Base>::get_big_unsigned_() const {
  return big_unsigned_;
}

template <unsigned char Base>
const bool BigInteger<Base>::get_sign_() const {
  return sign_;
}

// Arithmetic operators for BigNumber
template <unsigned char Base>
BigNumber<Base>& BigInteger<Base>::add(const BigNumber<Base>& other) const {
  return *(new BigInteger<Base>(*this + (BigInteger<Base>)other));
}

template <unsigned char Base>
BigNumber<Base>& BigInteger<Base>::subtract(
    const BigNumber<Base>& other) const {
  return *(new BigInteger<Base>(*this - (BigInteger<Base>)other));
}

template <unsigned char Base>
BigNumber<Base>& BigInteger<Base>::multiply(
    const BigNumber<Base>& other) const {
  return *(new BigInteger<Base>(*this * (BigInteger<Base>)other));
}

template <unsigned char Base>
BigNumber<Base>& BigInteger<Base>::divide(const BigNumber<Base>& other) const {
  return *(new BigInteger<Base>(*this / (BigInteger<Base>)other));
}

#endif
