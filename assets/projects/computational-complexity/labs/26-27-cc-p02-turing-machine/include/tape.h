/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 02: Turing Machine
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef TAPE_H_
#define TAPE_H_

#include <map>
#include <ostream>
#include <string>

#include "movement.h"
#include "symbol.h"

// A tape that is infinite in both directions, with its read/write head.
class Tape {
 public:
  // The head starts on the first symbol of the content.
  Tape(const Symbol& blank, const std::string& content);

  // Both act on the cell under the head.
  const Symbol& read() const;
  void write(const Symbol& symbol);
  // Moves the head one cell, or leaves it where it is.
  void move(Movement movement);

  // Writes the tape with the head between brackets, for example "_a[b]a_".
  friend std::ostream& operator<<(std::ostream&, const Tape&);

 private:
  // Symbol in a position, which is the blank if nothing was written there.
  const Symbol& at(int position) const;

  Symbol blank_;
  std::map<int, Symbol> cells_;  // Only the cells that are not blank.
  int head_ = 0;  // It can be negative: there is no first cell.
};

#endif
