/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef ALPHABET_H_
#define ALPHABET_H_

#include <ostream>
#include <set>
#include <string>

#include "symbol.h"

// A finite, non-empty set of symbols that never contains epsilon.
class Alphabet {
 public:
  // Spaces between the symbols are ignored.
  explicit Alphabet(const std::string& characters);

  bool includes(const Symbol& symbol) const;

  friend std::ostream& operator<<(std::ostream&, const Alphabet&);

 private:
  std::set<Symbol> symbols_;
};

#endif
