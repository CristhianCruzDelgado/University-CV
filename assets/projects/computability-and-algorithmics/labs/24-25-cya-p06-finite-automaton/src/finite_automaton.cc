/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 6: finite automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 17/10/2024
 * File finite_automaton.cc: implementation file.
 */

#include "finite_automaton.h"

// Default constructor
FiniteAutomaton::FiniteAutomaton() {}

// Destructor
FiniteAutomaton::~FiniteAutomaton() {}

// Getters
const Alphabet FiniteAutomaton::get_alphabet() const { return alphabet_; }
const std::vector<int> FiniteAutomaton::get_states() const { return states_; }
const int FiniteAutomaton::get_initial_state() const { return initial_state_; }
const std::vector<int> FiniteAutomaton::get_final_states() const { return final_states_; }
const std::vector<std::multimap<Symbol, int>> FiniteAutomaton::get_transition_function() const { return transition_function_; }

// Setters
void FiniteAutomaton::set_alphabet(const Alphabet& alphabet) { alphabet_ = alphabet; }
void FiniteAutomaton::set_states(const std::vector<int>& states) { states_ = states; }
void FiniteAutomaton::set_initial_state(const int& inital_state) { initial_state_ = inital_state; }
void FiniteAutomaton::set_final_states(const std::vector<int>& final_states) { final_states_ = final_states; }
void FiniteAutomaton::set_transition_function(const std::vector<std::multimap<Symbol, int>>& transition_function) { transition_function_ = transition_function; }

std::set<int> FiniteAutomaton::epsilon_closure(const std::set<int>& current_states) { 
  std::set<int> epsilon_closure = current_states;

  for (const int& state : current_states) {
    auto range = transition_function_[state].equal_range(Symbol('&'));
    for (auto it = range.first; it != range.second; ++it) epsilon_closure.insert(it->second);
  }

  return epsilon_closure;
}

bool FiniteAutomaton::is_accepted(String& string) { 
  std::set<int> current_states{initial_state_};
  current_states = epsilon_closure(current_states);

  for (int i = 0; i < string.length(); i++) {
    std::set<int> next_states;
    for (const int& state : current_states) {
      auto range = transition_function_[state].equal_range(string[i]); // next states with string[i]
      for (auto it = range.first; it != range.second; ++it) next_states.insert(it->second);
    }
    if (!next_states.empty()) current_states = epsilon_closure(next_states);
    else return false;
  }

  for (const int& state : current_states) for (const int& final_state : final_states_) if (state == final_state) return true;
  return false;
}

// input/output stream operator
std::istream& operator>>(std::istream& is, FiniteAutomaton& finite_automaton) { 
  // Line 1, 2 and 3
  Alphabet alphabet;
  int n_states, inital_state;

  std::string line;
  std::getline(is, line);
  std::istringstream input(line);
  input >> alphabet;
  if (input.fail()) throw BadFiniteAutomatonInput();
  finite_automaton.set_alphabet(alphabet);
  is >> n_states;
  if (is.fail() || n_states < 1) throw BadFiniteAutomatonInput();
  is >> inital_state;
  if (is.fail() || inital_state < 0 || inital_state > n_states - 1) throw BadFiniteAutomatonInput();
  finite_automaton.set_initial_state(inital_state);

  // Line 3 onwards
  std::vector<int> states, final_states;
  int state, is_final_state, n_transitions;
  std::vector<std::multimap<Symbol, int>> transition_function;
  std::multimap<Symbol, int> state_transitions;
  Symbol symbol;
  int next_state;

  for (int i = 0; i < n_states; i++) {
    is >> state >> is_final_state >> n_transitions;
    if (is.fail() || state < 0 || state > n_states - 1 || (is_final_state != 0 && is_final_state != 1)) throw BadFiniteAutomatonInput();
    states.push_back(state);
    if (is_final_state == 1) final_states.push_back(state);
    for (int j = 0; j < n_transitions; j++) {
      is >> symbol >> next_state;
      if (is.fail() || next_state < 0 || next_state > n_states - 1 || !alphabet.is_in(symbol)) throw BadFiniteAutomatonInput();
      state_transitions.insert({symbol, next_state});
    }
    transition_function.push_back(state_transitions);
    state_transitions.clear();
  }
  finite_automaton.set_states(states);
  finite_automaton.set_final_states(final_states);
  finite_automaton.set_transition_function(transition_function);

  return is; 
}

std::ostream& operator<<(std::ostream& os, const FiniteAutomaton& finite_automaton) { 
  os << "Σ: " << finite_automaton.get_alphabet() << "\nQ: ";
  for (const int& state : finite_automaton.get_states()) os << state << " ";
  os << "\n";
  os << "s: " << finite_automaton.get_initial_state() << "\nF: ";
  for (const int& state : finite_automaton.get_final_states()) os << state << " ";
  os << "\nδ:\n";
  for (const std::multimap<Symbol, int>& state_transitions : finite_automaton.get_transition_function()) {
    for (const std::pair<Symbol, int> transition : state_transitions) os << transition.first << "-" << transition.second << " ";
    os << "\n";
  }
  os << "\n";
  return os; 
}