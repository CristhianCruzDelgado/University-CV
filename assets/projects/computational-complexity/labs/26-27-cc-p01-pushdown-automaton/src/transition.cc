/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "transition.h"

std::ostream& operator<<(std::ostream& os, const Transition& transition) {
  return os << "(" << transition.state << ", " << transition.input << ", "
            << transition.stack_top << ") -> (" << transition.next_state
            << ", " << transition.push << ")";
}
