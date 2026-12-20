/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 02: Turing Machine
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef SYMBOL_H_
#define SYMBOL_H_

#include <ostream>

// A single character of an alphabet.
class Symbol {
 public:
  explicit Symbol(char character) : character_(character) {}

  friend bool operator==(const Symbol& lhs, const Symbol& rhs) {
    return lhs.character_ == rhs.character_;
  }
  friend bool operator<(const Symbol& lhs, const Symbol& rhs) {
    return lhs.character_ < rhs.character_;
  }
  friend std::ostream& operator<<(std::ostream& os, const Symbol& symbol) {
    return os << symbol.character_;
  }

 private:
  char character_;
};

#endif
