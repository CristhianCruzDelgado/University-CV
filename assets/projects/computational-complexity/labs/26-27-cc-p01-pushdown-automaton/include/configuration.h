/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef CONFIGURATION_H_
#define CONFIGURATION_H_

#include <cstddef>
#include <string>
#include <vector>

#include "symbol.h"
#include "transition.h"

// Instantaneous description of the automaton: what is left to compute.
struct Configuration {
  std::string state;
  std::size_t input_position;
  std::vector<Symbol> stack;  // The top is the last element.

  Configuration apply(const Transition& transition) const;

  friend bool operator<(const Configuration&, const Configuration&);
};

#endif
