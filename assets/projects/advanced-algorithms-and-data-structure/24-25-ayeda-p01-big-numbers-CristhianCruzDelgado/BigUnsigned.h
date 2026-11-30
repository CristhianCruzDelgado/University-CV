/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 1: big number representation
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 4/2/2025
 * File BigUnsigned.h: header file.
 */

#ifndef BIGUNSIGNED_H_
#define BIGUNSIGNED_H_

#include <cctype>
#include <iostream>
#include <string>
#include <vector>

class BigUnsigned {
 public:
  BigUnsigned(unsigned n = 0);
  BigUnsigned(const unsigned char*);
  BigUnsigned(const BigUnsigned&);

  BigUnsigned& operator=(const BigUnsigned&);

  const std::vector<unsigned char>& get_big_unsigned() const;

  friend std::istream& operator>>(std::istream&, BigUnsigned&);
  friend std::ostream& operator<<(std::ostream&, const BigUnsigned&);

  bool operator==(const BigUnsigned&) const;
  bool operator==(unsigned) const;
  friend bool operator<(const BigUnsigned&, const BigUnsigned&);

  BigUnsigned& operator++();
  BigUnsigned operator++(int);
  BigUnsigned& operator--();
  BigUnsigned operator--(int);

  BigUnsigned operator+(const BigUnsigned&) const;
  BigUnsigned operator-(const BigUnsigned&) const;
  BigUnsigned operator*(const BigUnsigned&) const;
  BigUnsigned operator/(const BigUnsigned&) const;
  BigUnsigned operator%(const BigUnsigned&) const;

 private:
  std::vector<unsigned char> big_unsigned_;
};

#endif