/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "word.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>

Word::Word(const std::string& characters) {
  bool has_epsilon = false;
  for (unsigned char character : characters) {
    if (std::isspace(character)) {
      continue;
    }
    const Symbol symbol(static_cast<char>(character));
    if (symbol.isEpsilon()) {
      has_epsilon = true;
    } else {
      symbols_.push_back(symbol);
    }
  }
  if (has_epsilon && !symbols_.empty()) {
    throw std::invalid_argument("Epsilon cannot be mixed with other symbols: " +
                                characters);
  }
}

Word Word::suffixFrom(std::size_t position) const {
  Word suffix;
  suffix.symbols_.assign(symbols_.begin() + position, symbols_.end());
  return suffix;
}

bool Word::isOver(const Alphabet& alphabet) const {
  return std::all_of(
      symbols_.begin(), symbols_.end(),
      [&alphabet](const Symbol& symbol) { return alphabet.includes(symbol); });
}

std::ostream& operator<<(std::ostream& os, const Word& word) {
  if (word.empty()) {
    return os << Symbol::Epsilon();
  }
  for (const Symbol& symbol : word.symbols_) {
    os << symbol;
  }
  return os;
}
