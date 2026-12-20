/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "configuration.h"

#include <tuple>

Configuration Configuration::apply(const Transition& transition) const {
  Configuration next = *this;
  next.state = transition.next_state;
  if (!transition.input.isEpsilon()) {
    ++next.input_position;
  }
  next.stack.pop_back();
  for (std::size_t i = transition.push.size(); i > 0; --i) {
    next.stack.push_back(transition.push[i - 1]);
  }
  return next;
}

bool operator<(const Configuration& lhs, const Configuration& rhs) {
  return std::tie(lhs.state, lhs.input_position, lhs.stack) <
         std::tie(rhs.state, rhs.input_position, rhs.stack);
}
