/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 4: hash search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 25/3/2025
 * File nif.h: header file.
 */

#ifndef NIF_H_
#define NIF_H_

#include <cstdlib>
#include <iostream>

class nif {
 public:
  nif() { nif_ = abs(rand() % 100000000); }
  nif(long number) : nif_(abs(number % 100000000)) {
    if (number < 0) {
      nif_ = 0;
    }
  }
  bool operator==(const nif& other) const { return nif_ == other.nif_; }
  bool operator<(const nif& other) const { return nif_ < other.nif_; }
  operator long() const { return nif_; }

  friend std::istream& operator>>(std::istream& is, nif& other) {
    long number;
    is >> number;
    other = nif(number);
    return is;
  }

  friend std::ostream& operator<<(std::ostream& os, const nif& other) {
    os << other.nif_;
    return os;
  }

 private:
  long nif_;
};

#endif