/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef PUSHDOWN_AUTOMATON_H_
#define PUSHDOWN_AUTOMATON_H_

#include <ostream>
#include <set>
#include <string>
#include <vector>

#include "alphabet.h"
#include "symbol.h"
#include "transition.h"

// Formal definition of a pushdown automaton that accepts by empty stack:
// M = (Q, Σ, Γ, δ, q0, Z0, ∅). An object of this class is always valid.
class PushdownAutomaton {
 public:
  // The elements of the definition, as they are read and not yet validated.
  struct Definition {
    std::set<std::string> states;
    Alphabet input_alphabet;
    Alphabet stack_alphabet;
    std::string initial_state;
    Symbol initial_stack_symbol;
    std::vector<Transition> transitions;
  };

  // Throws std::invalid_argument if the definition breaks a restriction.
  explicit PushdownAutomaton(Definition definition);

  const Alphabet& getInputAlphabet() const {
    return definition_.input_alphabet;
  }
  const std::string& getInitialState() const {
    return definition_.initial_state;
  }
  const Symbol& getInitialStackSymbol() const {
    return definition_.initial_stack_symbol;
  }
  // δ(state, input, stack_top), without the epsilon transitions unless input
  // is epsilon.
  std::vector<Transition> getTransitions(const std::string& state,
                                         const Symbol& input,
                                         const Symbol& stack_top) const;

  friend std::ostream& operator<<(std::ostream&, const PushdownAutomaton&);

 private:
  void validate() const;
  void validateTransition(const Transition& transition) const;

  Definition definition_;
};

#endif
