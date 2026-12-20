/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 02: Turing Machine
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "tape.h"

#include <algorithm>

Tape::Tape(const Symbol& blank, const std::string& content) : blank_(blank) {
  int position = 0;
  for (char character : content) {
    cells_.insert({position++, Symbol(character)});
  }
}

const Symbol& Tape::read() const {
  return at(head_);
}

// A blank is never stored, so a cell that becomes blank is erased.
void Tape::write(const Symbol& symbol) {
  cells_.erase(head_);
  if (!(symbol == blank_)) {
    cells_.insert({head_, symbol});
  }
}

void Tape::move(Movement movement) {
  switch (movement) {
    case Movement::kLeft: --head_; break;
    case Movement::kRight: ++head_; break;
    case Movement::kStay: break;
  }
}

const Symbol& Tape::at(int position) const {
  const auto cell = cells_.find(position);
  return cell == cells_.end() ? blank_ : cell->second;
}

// Shows the cells from the first to the last one that matters: those written
// and the one under the head, with a blank at each end.
std::ostream& operator<<(std::ostream& os, const Tape& tape) {
  int first = tape.head_;
  int last = tape.head_;
  if (!tape.cells_.empty()) {
    first = std::min(first, tape.cells_.begin()->first);
    last = std::max(last, tape.cells_.rbegin()->first);
  }
  os << tape.blank_;
  for (int position = first; position <= last; ++position) {
    if (position == tape.head_) {
      os << "[" << tape.at(position) << "]";
    } else {
      os << tape.at(position);
    }
  }
  return os << tape.blank_;
}
