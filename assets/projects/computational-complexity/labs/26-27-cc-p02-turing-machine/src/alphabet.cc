/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 02: Turing Machine
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "alphabet.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>

Alphabet::Alphabet(const std::string& characters) {
  for (unsigned char character : characters) {
    if (!std::isspace(character)) {
      symbols_.insert(Symbol(static_cast<char>(character)));
    }
  }
  if (symbols_.empty()) {
    throw std::invalid_argument("An alphabet cannot be empty");
  }
}

bool Alphabet::includes(const Symbol& symbol) const {
  return symbols_.count(symbol) > 0;
}

bool Alphabet::isSubsetOf(const Alphabet& other) const {
  return std::includes(other.symbols_.begin(), other.symbols_.end(),
                       symbols_.begin(), symbols_.end());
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
