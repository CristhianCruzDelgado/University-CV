/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef TRANSITION_H_
#define TRANSITION_H_

#include <ostream>
#include <string>

#include "symbol.h"
#include "word.h"

// (next_state, push) ∈ δ(state, input, stack_top)
struct Transition {
  std::string state;
  Symbol input;
  Symbol stack_top;
  std::string next_state;
  Word push;
};

std::ostream& operator<<(std::ostream&, const Transition&);

#endif
