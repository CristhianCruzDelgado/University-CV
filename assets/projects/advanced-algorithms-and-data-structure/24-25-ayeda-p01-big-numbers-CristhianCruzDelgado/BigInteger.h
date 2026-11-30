/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 1: big number representation
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 4/2/2025
 * File BigInteger.h: header file.
 */

#ifndef BIGINTEGER_H_
#define BIGINTEGER_H_

#include <cctype>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "BigUnsigned.h"

class BigInteger {
 public:
  BigInteger(int n = 0);
  BigInteger(const unsigned char*);
  BigInteger(const BigUnsigned&);
  BigInteger(const BigInteger&);

  BigInteger& operator=(const BigInteger&);

  const BigUnsigned& get_big_unsigned() const;

  friend std::istream& operator>>(std::istream&, BigInteger&);
  friend std::ostream& operator<<(std::ostream&, const BigInteger&);

  bool operator==(const BigInteger&) const;
  friend bool operator<(const BigInteger&, const BigInteger&);

  BigInteger& operator++();
  BigInteger operator++(int);
  BigInteger& operator--();
  BigInteger operator--(int);

  BigInteger operator+(const BigInteger&) const;
  BigInteger operator-(const BigInteger&) const;
  BigInteger operator*(const BigInteger&) const;
  BigInteger operator/(const BigInteger&) const;
  BigInteger operator%(const BigInteger&) const;

 private:
  BigUnsigned big_unsigned_;
  bool sign_bit_;
};

#endif