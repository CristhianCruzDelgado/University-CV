/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "pushdown-automaton.h"

#include <algorithm>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {

void require(bool condition, const std::string& broken_restriction) {
  if (!condition) {
    throw std::invalid_argument("Invalid automaton: " + broken_restriction);
  }
}

}  // namespace

PushdownAutomaton::PushdownAutomaton(Definition definition)
    : definition_(std::move(definition)) {
  validate();
}

void PushdownAutomaton::validate() const {
  require(!definition_.states.empty(), "Q = ∅");
  require(definition_.states.count(definition_.initial_state) > 0, "q0 ∉ Q");
  require(
      definition_.stack_alphabet.includes(definition_.initial_stack_symbol),
      "Z0 ∉ Γ");
  require(!definition_.transitions.empty(), "δ has no transitions");
  for (const Transition& transition : definition_.transitions) {
    validateTransition(transition);
  }
}

void PushdownAutomaton::validateTransition(const Transition& transition) const {
  std::ostringstream location;
  location << " in the transition " << transition;
  require(definition_.states.count(transition.state) > 0,
          "current state ∉ Q" + location.str());
  require(transition.input.isEpsilon() ||
              definition_.input_alphabet.includes(transition.input),
          "input symbol ∉ Σ ∪ {ε}" + location.str());
  require(definition_.stack_alphabet.includes(transition.stack_top),
          "stack symbol ∉ Γ" + location.str());
  require(definition_.states.count(transition.next_state) > 0,
          "next state ∉ Q" + location.str());
  require(transition.push.isOver(definition_.stack_alphabet),
          "pushed word ∉ Γ*" + location.str());
}

std::vector<Transition> PushdownAutomaton::getTransitions(
    const std::string& state,
    const Symbol& input,
    const Symbol& stack_top) const {
  std::vector<Transition> matching;
  std::copy_if(definition_.transitions.begin(), definition_.transitions.end(),
               std::back_inserter(matching),
               [&](const Transition& transition) {
                 return transition.state == state &&
                        transition.input == input &&
                        transition.stack_top == stack_top;
               });
  return matching;
}

std::ostream& operator<<(std::ostream& os, const PushdownAutomaton& automaton) {
  const PushdownAutomaton::Definition& definition = automaton.definition_;
  os << "Pushdown automaton (acceptance by empty stack)\nQ:  ";
  for (const std::string& state : definition.states) {
    os << state << " ";
  }
  os << "\nΣ:  " << definition.input_alphabet
     << "\nΓ:  " << definition.stack_alphabet
     << "\nq0: " << definition.initial_state
     << "\nZ0: " << definition.initial_stack_symbol << "\nδ:\n";
  for (const Transition& transition : definition.transitions) {
    os << "    " << transition << "\n";
  }
  return os;
}
