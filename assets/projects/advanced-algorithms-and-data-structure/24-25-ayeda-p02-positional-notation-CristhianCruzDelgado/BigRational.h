/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 2: positional notation for big numbers
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 18/2/2025
 * File BigRational.h: header file.
 */

#ifndef BIGRATIONAL_H_
#define BIGRATIONAL_H_

#include <iostream>

#include "BigInteger.h"
#include "BigUnsigned.h"

// Definition

template <unsigned char B>
class BigRational;

template <unsigned char B>
std::istream& operator>>(std::istream&, BigRational<B>&);
template <unsigned char B>
std::ostream& operator<<(std::ostream&, const BigRational<B>&);

template <unsigned char B>
bool operator==(const BigRational<B>&, const BigRational<B>&);
template <unsigned char B>
bool operator<(const BigRational<B>&, const BigRational<B>&);

template <unsigned char B>
BigRational<B> operator+(const BigRational<B>&, const BigRational<B>&);
template <unsigned char B>
BigRational<B> operator-(const BigRational<B>&, const BigRational<B>&);
template <unsigned char B>
BigRational<B> operator*(const BigRational<B>&, const BigRational<B>&);
template <unsigned char B>
BigRational<B> operator/(const BigRational<B>&, const BigRational<B>&);

template <unsigned char Base>
class BigRational {
 public:
  BigRational(const BigInteger<Base>& n = 0, const BigUnsigned<Base>& d = 1);

  BigRational<Base>& operator=(const BigRational<Base>&);

  friend std::istream& operator>> <>(std::istream&, BigRational<Base>&);
  friend std::ostream& operator<< <>(std::ostream&, const BigRational<Base>&);

  friend bool operator== <>(const BigRational<Base>&, const BigRational<Base>&);
  friend bool operator< <>(const BigRational<Base>&, const BigRational<Base>&);

  friend BigRational<Base> operator+ <>(const BigRational<Base>&,  //
                                        const BigRational<Base>&);
  friend BigRational<Base> operator- <>(const BigRational<Base>&,  //
                                        const BigRational<Base>&);
  friend BigRational<Base> operator* <>(const BigRational<Base>&,  //
                                        const BigRational<Base>&);
  friend BigRational<Base> operator/ <>(const BigRational<Base>&,  //
                                        const BigRational<Base>&);

 private:
  BigInteger<Base> big_num_;
  BigUnsigned<Base> big_den_;
};

// Implementation

// Constructor
template <unsigned char Base>
BigRational<Base>::BigRational(const BigInteger<Base>& num,
                               const BigUnsigned<Base>& den) {
  if (den == 0) {
    big_num_ = 0;
    big_den_ = 1;
  } else {
    BigInteger<Base> mcd_ = gcd(num, BigInteger<Base>(den));
    big_num_ = num / mcd_;
    big_den_ = den / mcd_.get_big_unsigned_();
  }
}

// Overloads
// Assignment operator:
template <unsigned char Base>
BigRational<Base>& BigRational<Base>::operator=(
    const BigRational<Base>& other) {
  if (this != &other) {
    big_num_ = other.big_num_;
    big_den_ = other.big_den_;
  }
  return *this;
}

// Stream extraction and insertion operators:
template <unsigned char Base>
std::istream& operator>>(std::istream& is, BigRational<Base>& big_rational) {
  BigInteger<Base> num;
  char side_bar;
  BigUnsigned<Base> den;
  is >> num >> side_bar >> den;
  big_rational = BigRational<Base>(num, den);
  return is;
}

template <unsigned char Base>
std::ostream& operator<<(std::ostream& os,
                         const BigRational<Base>& big_rational) {
  os << big_rational.big_num_ << " / " << big_rational.big_den_;
  return os;
}

// Comparison operators:
template <unsigned char Base>
bool operator==(const BigRational<Base>& obj, const BigRational<Base>& other) {
  return (obj.big_num_ == other.big_num_) && (obj.big_den_ == other.big_den_);
}

template <unsigned char Base>
bool operator<(const BigRational<Base>& obj, const BigRational<Base>& other) {
  BigRational<Base> copy1 = obj, copy2 = other;
  return (obj.big_num_ / BigInteger<Base>(obj.big_den_) <
          other.big_num_ / BigInteger<Base>(other.big_den_));
}

// Arithmetic operators
template <unsigned char Base>
BigRational<Base> operator+(const BigRational<Base>& obj,
                            const BigRational<Base>& other) {
  BigInteger<Base> big_num = obj.big_num_ * BigInteger<Base>(other.big_den_) +
                             BigInteger<Base>(obj.big_den_) * other.big_num_;
  BigUnsigned<Base> big_den = obj.big_den_ * other.big_den_;
  return BigRational<Base>(big_num, big_den);
}

template <unsigned char Base>
BigRational<Base> operator-(const BigRational<Base>& obj,
                            const BigRational<Base>& other) {
  BigInteger<Base> big_num = obj.big_num_ * BigInteger<Base>(other.big_den_) -
                             BigInteger<Base>(obj.big_den_) * other.big_num_;
  BigUnsigned<Base> big_den = obj.big_den_ * other.big_den_;
  return BigRational<Base>(big_num, big_den);
}

template <unsigned char Base>
BigRational<Base> operator*(const BigRational<Base>& obj,
                            const BigRational<Base>& other) {
  BigInteger<Base> big_num = obj.big_num_ * other.big_num_;
  BigUnsigned<Base> big_den = obj.big_den_ * other.big_den_;
  return BigRational<Base>(big_num, big_den);
}

template <unsigned char Base>
BigRational<Base> operator/(const BigRational<Base>& obj,
                            const BigRational<Base>& other) {
  BigInteger<Base> big_num = obj.big_num_ * BigInteger<Base>(other.big_den_);
  bool sign = (obj.big_num_.get_sign_() != other.big_num_.get_sign_());
  big_num = BigInteger<Base>(big_num.get_big_unsigned_(), sign);
  BigUnsigned<Base> big_den = obj.big_den_ * other.big_num_.get_big_unsigned_();
  return BigRational<Base>(big_num, big_den);
}

#endif