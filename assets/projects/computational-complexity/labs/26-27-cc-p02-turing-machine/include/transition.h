/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 02: Turing Machine
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef TRANSITION_H_
#define TRANSITION_H_

#include <ostream>
#include <string>
#include <vector>

#include "movement.h"
#include "symbol.h"

// What the machine does on one tape.
struct TapeAction {
  Symbol write;
  Movement movement;
};

// δ(state, read) = (next_state, actions), with one element for each tape.
struct Transition {
  std::string state;
  std::vector<Symbol> read;
  std::string next_state;
  std::vector<TapeAction> actions;
};

// Writes it as (q, r1, ..., rk) -> (q', w1 m1, ..., wk mk).
std::ostream& operator<<(std::ostream&, const Transition&);

#endif
