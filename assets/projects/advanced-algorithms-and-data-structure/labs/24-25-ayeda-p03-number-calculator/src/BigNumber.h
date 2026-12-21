/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 3: big number calculator
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 11/3/2025
 * File BigNumber.h: template implementation file.
 */

#ifndef BIGNUMBER_H_
#define BIGNUMBER_H_

#include <iostream>
#include <string>

#include "BigNumberException.h"

template <unsigned char Base>
class BigNumber;

template <unsigned char Base>
class BigRational;

template <unsigned char Base>
class BigInteger;

template <unsigned char Base>
class BigUnsigned;

template <unsigned char B>
std::istream& operator>>(std::istream&, BigNumber<B>&);
template <unsigned char B>
std::ostream& operator<<(std::ostream&, const BigNumber<B>&);

template <unsigned char Base>
class BigNumber {
 public:
  static BigNumber<Base>* create(const char*);

  virtual operator BigUnsigned<Base>() const = 0;
  virtual operator BigInteger<Base>() const = 0;
  virtual operator BigRational<Base>() const = 0;

  friend std::istream& operator>> <>(std::istream&, BigNumber<Base>&);
  friend std::ostream& operator<< <>(std::ostream&, const BigNumber<Base>&);

  virtual BigNumber<Base>& add(const BigNumber<Base>&) const = 0;
  virtual BigNumber<Base>& subtract(const BigNumber<Base>&) const = 0;
  virtual BigNumber<Base>& multiply(const BigNumber<Base>&) const = 0;
  virtual BigNumber<Base>& divide(const BigNumber<Base>&) const = 0;

 protected:
  virtual std::istream& read(std::istream&) = 0;
  virtual std::ostream& write(std::ostream&) const = 0;
};

template <unsigned char Base>
BigNumber<Base>* BigNumber<Base>::create(const char* array) {
  if (!array) {
    throw BigNumberEmptyArray();
  }
  std::string big_number(array);
  char big_number_type = big_number.back();
  big_number.pop_back();
  switch (big_number_type) {
    case 'u': {
      return new BigUnsigned<Base>(
          reinterpret_cast<const unsigned char*>(big_number.c_str()));
    }
    case 'i': {
      return new BigInteger<Base>(
          reinterpret_cast<const unsigned char*>(big_number.c_str()));
    }
    case 'r': {
      size_t side_bar_position = big_number.find('/');
      if (side_bar_position == std::string::npos) {
        throw BigNumberBadDigit();
      }
      std::string numerator(big_number.begin(),
                            big_number.begin() + side_bar_position);
      std::string denominator(big_number.begin() + side_bar_position + 1,
                              big_number.end());
      BigInteger<Base> big_integer(
          reinterpret_cast<const unsigned char*>(numerator.c_str()));
      BigUnsigned<Base> big_unsigned(
          reinterpret_cast<const unsigned char*>(denominator.c_str()));
      return new BigRational<Base>(big_integer, big_unsigned);
    }
    default: {
      throw BigNumberBadDigit();
    }
  }
}

template <unsigned char Base>
std::istream& operator>>(std::istream& is, BigNumber<Base>& big_number) {
  return big_number.read(is);
}

template <unsigned char Base>
std::ostream& operator<<(std::ostream& os, const BigNumber<Base>& big_number) {
  return big_number.write(os);
}

#endif