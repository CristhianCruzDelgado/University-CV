/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 02: Turing Machine
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef TURING_MACHINE_H_
#define TURING_MACHINE_H_

#include <cstddef>
#include <map>
#include <ostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "alphabet.h"
#include "symbol.h"
#include "transition.h"

// Formal definition of a deterministic multitape Turing machine:
// M = (Q, Σ, Γ, q0, b, F, δ). An object of this class is always valid.
class TuringMachine {
 public:
  // The elements of the definition, as they are read and not yet validated.
  struct Definition {
    std::set<std::string> states;
    Alphabet input_alphabet;
    Alphabet tape_alphabet;
    std::string initial_state;
    Symbol blank;
    std::set<std::string> final_states;
    std::size_t number_of_tapes;
    std::vector<Transition> transitions;
  };

  // Throws std::invalid_argument if the definition breaks a restriction.
  explicit TuringMachine(Definition definition);

  const Alphabet& getInputAlphabet() const {
    return definition_.input_alphabet;
  }
  const std::string& getInitialState() const {
    return definition_.initial_state;
  }
  const Symbol& getBlank() const { return definition_.blank; }
  std::size_t getNumberOfTapes() const { return definition_.number_of_tapes; }
  // True if the state is in F.
  bool isFinal(const std::string& state) const;
  // Returns nullptr if δ(state, read) is undefined.
  const Transition* findTransition(const std::string& state,
                                   const std::vector<Symbol>& read) const;

  friend std::ostream& operator<<(std::ostream&, const TuringMachine&);

 private:
  // Domain of δ: the state and the symbol read on each tape.
  using TransitionKey = std::pair<std::string, std::vector<Symbol>>;

  // Checks the restrictions between Q, Σ, Γ, q0, b and F.
  void validateElements() const;
  // Checks that a transition only uses states of Q and symbols of Γ.
  void validateTransition(const Transition& transition) const;
  // Builds δ, which must be a function: one transition at most for each pair
  // of state and read symbols.
  void indexTransitions();

  Definition definition_;
  std::map<TransitionKey, Transition> transition_function_;
};

#endif
