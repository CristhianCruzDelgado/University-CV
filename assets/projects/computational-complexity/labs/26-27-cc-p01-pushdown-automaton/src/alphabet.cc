/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "alphabet.h"

#include <cctype>
#include <stdexcept>

Alphabet::Alphabet(const std::string& characters) {
  for (unsigned char character : characters) {
    if (std::isspace(character)) {
      continue;
    }
    const Symbol symbol(static_cast<char>(character));
    if (symbol.isEpsilon()) {
      throw std::invalid_argument("An alphabet cannot contain epsilon");
    }
    symbols_.insert(symbol);
  }
  if (symbols_.empty()) {
    throw std::invalid_argument("An alphabet cannot be empty");
  }
}

bool Alphabet::includes(const Symbol& symbol) const {
  return symbols_.count(symbol) > 0;
}

std::ostream& operator<<(std::ostream& os, const Alphabet& alphabet) {
  os << "{";
  const char* separator = "";
  for (const Symbol& symbol : alphabet.symbols_) {
    os << separator << symbol;
    separator = ", ";
  }
  return os << "}";
}
