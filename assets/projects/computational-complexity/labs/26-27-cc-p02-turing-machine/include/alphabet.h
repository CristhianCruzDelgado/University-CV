/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 02: Turing Machine
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef ALPHABET_H_
#define ALPHABET_H_

#include <ostream>
#include <set>
#include <string>

#include "symbol.h"

// A finite and non-empty set of symbols.
class Alphabet {
 public:
  // Spaces between the symbols are ignored. Throws std::invalid_argument if
  // there are no symbols.
  explicit Alphabet(const std::string& characters);

  bool includes(const Symbol& symbol) const;
  // True if every symbol is also in the other alphabet.
  bool isSubsetOf(const Alphabet& other) const;

  friend std::ostream& operator<<(std::ostream&, const Alphabet&);

 private:
  std::set<Symbol> symbols_;
};

#endif
