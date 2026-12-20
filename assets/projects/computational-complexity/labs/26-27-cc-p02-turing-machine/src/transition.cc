/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 02: Turing Machine
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "transition.h"

std::ostream& operator<<(std::ostream& os, const Transition& transition) {
  os << "(" << transition.state;
  for (const Symbol& symbol : transition.read) {
    os << ", " << symbol;
  }
  os << ") -> (" << transition.next_state;
  for (const TapeAction& action : transition.actions) {
    os << ", " << action.write << " " << action.movement;
  }
  return os << ")";
}
