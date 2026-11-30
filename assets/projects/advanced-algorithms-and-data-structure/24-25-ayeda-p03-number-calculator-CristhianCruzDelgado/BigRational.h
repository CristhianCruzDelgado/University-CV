/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 3: big number calculator
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 11/3/2025
 * File BigRational.h: template implementation file.
 */

#ifndef BIGRATIONAL_H_
#define BIGRATIONAL_H_

#include "BigNumber.h"
//
#include "BigInteger.h"
#include "BigUnsigned.h"

template <unsigned char Base>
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
class BigRational : public BigNumber<Base> {
 public:
  BigRational(const BigInteger<Base>& n = 0, const BigUnsigned<Base>& d = 1);

  operator BigUnsigned<Base>() const;
  operator BigInteger<Base>() const;
  operator BigRational<Base>() const;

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

  BigNumber<Base>& add(const BigNumber<Base>&) const;
  BigNumber<Base>& subtract(const BigNumber<Base>&) const;
  BigNumber<Base>& multiply(const BigNumber<Base>&) const;
  BigNumber<Base>& divide(const BigNumber<Base>&) const;

 protected:
  std::istream& read(std::istream&);
  std::ostream& write(std::ostream&) const;

 private:
  BigInteger<Base> big_integer_;
  BigUnsigned<Base> big_unsigned_;
};

// Constructor
template <unsigned char Base>
BigRational<Base>::BigRational(const BigInteger<Base>& big_integer,
                               const BigUnsigned<Base>& big_unsigned) {
  if (big_unsigned == 0) {
    throw BigNumberDivisionByZero();
  }
  BigInteger<Base> mcd_bi_bu = gcd(big_integer, BigInteger<Base>(big_unsigned));
  if (!(mcd_bi_bu == BigInteger<Base>())) {
    big_integer_ = big_integer / mcd_bi_bu;
    big_unsigned_ = big_unsigned / mcd_bi_bu.get_big_unsigned_();
  } else {
    big_integer_ = big_integer;
    big_unsigned_ = big_unsigned;
  }
}

// Type conversion
template <unsigned char Base>
BigRational<Base>::operator BigUnsigned<Base>() const {
  return BigUnsigned<Base>(big_integer_.get_big_unsigned_() / big_unsigned_);
}

template <unsigned char Base>
BigRational<Base>::operator BigInteger<Base>() const {
  return BigInteger<Base>(big_integer_ / BigInteger<Base>(big_unsigned_));
}

template <unsigned char Base>
BigRational<Base>::operator BigRational<Base>() const {
  return *this;
}

// Overloads
// Assignment operator:
template <unsigned char Base>
BigRational<Base>& BigRational<Base>::operator=(
    const BigRational<Base>& other) {
  if (this != &other) {
    big_integer_ = other.big_integer_;
    big_unsigned_ = other.big_unsigned_;
  }
  return *this;
}

// Stream extraction and insertion operators:
template <unsigned char Base>
std::istream& BigRational<Base>::read(std::istream& is) {
  is >> *this;
  return is;
}

template <unsigned char Base>
std::ostream& BigRational<Base>::write(std::ostream& os) const {
  os << *this;
  return os;
}

template <unsigned char Base>
std::istream& operator>>(std::istream& is, BigRational<Base>& big_rational) {
  std::string string{};
  is >> string;
  size_t side_bar_position = string.find('/');
  if (side_bar_position == std::string::npos) {
    throw BigNumberBadDigit();
  }
  std::string numerator(string.begin(), string.begin() + side_bar_position);
  std::string denominator(string.begin() + side_bar_position + 1, string.end());
  BigInteger<Base> big_integer(
      reinterpret_cast<const unsigned char*>(numerator.c_str()));
  BigUnsigned<Base> big_unsigned(
      reinterpret_cast<const unsigned char*>(denominator.c_str()));
  big_rational = BigRational<Base>(big_integer, big_unsigned);
  return is;
}

template <unsigned char Base>
std::ostream& operator<<(std::ostream& os,
                         const BigRational<Base>& big_rational) {
  if (big_rational.big_unsigned_ == 1) {
    os << big_rational.big_integer_;
  } else {
    os << big_rational.big_integer_ << "/" << big_rational.big_unsigned_;
  }
  return os;
}

// Comparison operators:
template <unsigned char Base>
bool operator==(const BigRational<Base>& obj, const BigRational<Base>& other) {
  return (obj.big_integer_ == other.big_integer_) &&
         (obj.big_unsigned_ == other.big_unsigned_);
}

template <unsigned char Base>
bool operator<(const BigRational<Base>& obj, const BigRational<Base>& other) {
  return (obj.big_integer_ / BigInteger<Base>(obj.big_unsigned_) <
          other.big_integer_ / BigInteger<Base>(other.big_unsigned_));
}

// Global arithmetic operators
template <unsigned char Base>
BigRational<Base> operator+(const BigRational<Base>& obj,
                            const BigRational<Base>& other) {
  BigInteger<Base> big_num(
      obj.big_integer_ * BigInteger<Base>(other.big_unsigned_) +
      BigInteger<Base>(obj.big_unsigned_) * other.big_integer_);
  BigUnsigned<Base> big_den(obj.big_unsigned_ * other.big_unsigned_);
  return BigRational<Base>(big_num, big_den);
}

template <unsigned char Base>
BigRational<Base> operator-(const BigRational<Base>& obj,
                            const BigRational<Base>& other) {
  BigInteger<Base> big_num(
      obj.big_integer_ * BigInteger<Base>(other.big_unsigned_) -
      BigInteger<Base>(obj.big_unsigned_) * other.big_integer_);
  BigUnsigned<Base> big_den(obj.big_unsigned_ * other.big_unsigned_);
  return BigRational<Base>(big_num, big_den);
}

template <unsigned char Base>
BigRational<Base> operator*(const BigRational<Base>& obj,
                            const BigRational<Base>& other) {
  BigInteger<Base> big_num(obj.big_integer_ * other.big_integer_);
  BigUnsigned<Base> big_den(obj.big_unsigned_ * other.big_unsigned_);
  return BigRational<Base>(big_num, big_den);
}

template <unsigned char Base>
BigRational<Base> operator/(const BigRational<Base>& obj,
                            const BigRational<Base>& other) {
  BigInteger<Base> big_num(obj.big_integer_ *
                           BigInteger<Base>(other.big_unsigned_));
  bool sign(obj.big_integer_.get_sign_() != other.big_integer_.get_sign_());
  big_num = BigInteger<Base>(big_num.get_big_unsigned_(), sign);
  BigUnsigned<Base> big_den(obj.big_unsigned_ *
                            other.big_integer_.get_big_unsigned_());
  return BigRational<Base>(big_num, big_den);
}

// Arithmetic operators for BigNumber
template <unsigned char Base>
BigNumber<Base>& BigRational<Base>::add(const BigNumber<Base>& other) const {
  return *(new BigRational<Base>(*this + (BigRational<Base>)other));
}

template <unsigned char Base>
BigNumber<Base>& BigRational<Base>::subtract(
    const BigNumber<Base>& other) const {
  return *(new BigRational<Base>(*this - (BigRational<Base>)other));
}

template <unsigned char Base>
BigNumber<Base>& BigRational<Base>::multiply(
    const BigNumber<Base>& other) const {
  return *(new BigRational<Base>(*this * (BigRational<Base>)other));
}

template <unsigned char Base>
BigNumber<Base>& BigRational<Base>::divide(const BigNumber<Base>& other) const {
  return *(new BigRational<Base>(*this / (BigRational<Base>)other));
}

#endif
