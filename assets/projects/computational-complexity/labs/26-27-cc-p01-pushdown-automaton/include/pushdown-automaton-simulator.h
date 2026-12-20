/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef PUSHDOWN_AUTOMATON_SIMULATOR_H_
#define PUSHDOWN_AUTOMATON_SIMULATOR_H_

#include <vector>

#include "configuration.h"
#include "pushdown-automaton.h"
#include "simulation-observer.h"
#include "transition.h"
#include "word.h"

// Decides whether a word is accepted by empty stack, with a depth-first search
// over the configurations of the automaton.
class PushdownAutomatonSimulator {
 public:
  PushdownAutomatonSimulator(const PushdownAutomaton& automaton,
                             SimulationObserver& observer)
      : automaton_(automaton), observer_(observer) {}

  // Throws std::invalid_argument if the word is not over the input alphabet,
  // and std::runtime_error if the search exceeds the limit of configurations.
  bool accepts(const Word& word) const;

 private:
  std::vector<Transition> findApplicable(
      const Word& word, const Configuration& configuration) const;

  const PushdownAutomaton& automaton_;
  SimulationObserver& observer_;
};

#endif
