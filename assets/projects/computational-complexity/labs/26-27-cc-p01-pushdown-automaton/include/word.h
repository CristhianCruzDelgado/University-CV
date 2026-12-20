/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef WORD_H_
#define WORD_H_

#include <cstddef>
#include <ostream>
#include <string>
#include <vector>

#include "alphabet.h"
#include "symbol.h"

// A sequence of symbols. The empty word is written as epsilon.
class Word {
 public:
  Word() = default;
  // Spaces are ignored; "" and "." are both the empty word.
  explicit Word(const std::string& characters);

  bool empty() const { return symbols_.empty(); }
  std::size_t size() const { return symbols_.size(); }
  const Symbol& operator[](std::size_t index) const { return symbols_[index]; }
  Word suffixFrom(std::size_t position) const;
  bool isOver(const Alphabet& alphabet) const;

  friend std::ostream& operator<<(std::ostream&, const Word&);

 private:
  std::vector<Symbol> symbols_;
};

#endif
