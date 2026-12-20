/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef SYMBOL_H_
#define SYMBOL_H_

#include <ostream>

// A single character of an alphabet, or epsilon (written as '.').
class Symbol {
 public:
  explicit Symbol(char character) : character_(character) {}
  static Symbol Epsilon() { return Symbol(kEpsilon); }

  bool isEpsilon() const { return character_ == kEpsilon; }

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
  static constexpr char kEpsilon = '.';
  char character_;
};

#endif
