/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 02: Turing Machine
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "turing-machine.h"

#include <algorithm>
#include <sstream>
#include <stdexcept>

namespace {

// Throws std::invalid_argument if the condition does not hold.
void require(bool condition, const std::string& broken_restriction) {
  if (!condition) {
    throw std::invalid_argument("Invalid machine: " + broken_restriction);
  }
}

// Writes the names of the states separated by a space.
void writeStates(std::ostream& os, const std::set<std::string>& states) {
  for (const std::string& state : states) {
    os << state << " ";
  }
}

}  // namespace

TuringMachine::TuringMachine(Definition definition)
    : definition_(std::move(definition)) {
  validateElements();
  indexTransitions();
}

void TuringMachine::validateElements() const {
  const std::set<std::string>& states = definition_.states;
  const std::set<std::string>& final_states = definition_.final_states;
  require(!states.empty(), "Q = ∅");
  require(states.count(definition_.initial_state) > 0, "q0 ∉ Q");
  require(definition_.tape_alphabet.includes(definition_.blank), "b ∉ Γ");
  require(!definition_.input_alphabet.includes(definition_.blank), "b ∈ Σ");
  require(definition_.input_alphabet.isSubsetOf(definition_.tape_alphabet),
          "Σ ⊈ Γ");
  require(std::includes(states.begin(), states.end(), final_states.begin(),
                        final_states.end()),
          "F ⊈ Q");
  require(definition_.number_of_tapes > 0, "there are no tapes");
}

void TuringMachine::validateTransition(const Transition& transition) const {
  std::ostringstream location;
  location << " in the transition " << transition;
  const Alphabet& tape_alphabet = definition_.tape_alphabet;
  require(definition_.states.count(transition.state) > 0,
          "current state ∉ Q" + location.str());
  require(definition_.states.count(transition.next_state) > 0,
          "next state ∉ Q" + location.str());
  for (const Symbol& symbol : transition.read) {
    require(tape_alphabet.includes(symbol),
            "read symbol ∉ Γ" + location.str());
  }
  for (const TapeAction& action : transition.actions) {
    require(tape_alphabet.includes(action.write),
            "written symbol ∉ Γ" + location.str());
  }
}

void TuringMachine::indexTransitions() {
  for (const Transition& transition : definition_.transitions) {
    validateTransition(transition);
    const bool is_new =
        transition_function_
            .insert({{transition.state, transition.read}, transition})
            .second;
    require(is_new, "it is not deterministic, " + transition.state +
                        " has two transitions for the same symbols");
  }
}

bool TuringMachine::isFinal(const std::string& state) const {
  return definition_.final_states.count(state) > 0;
}

const Transition* TuringMachine::findTransition(
    const std::string& state, const std::vector<Symbol>& read) const {
  const auto found = transition_function_.find({state, read});
  return found == transition_function_.end() ? nullptr : &found->second;
}

// Writes the seven elements, so that the user can check what was loaded.
std::ostream& operator<<(std::ostream& os, const TuringMachine& machine) {
  const TuringMachine::Definition& definition = machine.definition_;
  os << "Turing machine with " << definition.number_of_tapes
     << " tape(s)\nQ:  ";
  writeStates(os, definition.states);
  os << "\nΣ:  " << definition.input_alphabet
     << "\nΓ:  " << definition.tape_alphabet
     << "\nq0: " << definition.initial_state << "\nb:  " << definition.blank
     << "\nF:  ";
  writeStates(os, definition.final_states);
  os << "\nδ:\n";
  for (const Transition& transition : definition.transitions) {
    os << "    " << transition << "\n";
  }
  return os;
}
