/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 6: finite automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 17/10/2024
 * File finite_automaton.h: declaration file.
 */

#ifndef FINITE_AUTOMATON_H_
#define FINITE_AUTOMATON_H_

#include "alphabet.h"
#include "string.h"

#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

class FiniteAutomaton {
 public:
  // Default constructor
  FiniteAutomaton();
  // Destructor
  ~FiniteAutomaton();
  // Getters
  const Alphabet get_alphabet() const;
  const std::vector<int> get_states() const;
  const int get_initial_state() const;
  const std::vector<int> get_final_states() const;
  const std::vector<std::multimap<Symbol, int>> get_transition_function() const;
  // Setters
  void set_alphabet(const Alphabet&);
  void set_states(const std::vector<int>&);
  void set_initial_state(const int&);
  void set_final_states(const std::vector<int>&);
  void set_transition_function(const std::vector<std::multimap<Symbol, int>>&);

  std::set<int> epsilon_closure(const std::set<int>&);
  bool is_accepted(String&);

 private:
  Alphabet alphabet_;
  std::vector<int> states_; // can not be empty
  int initial_state_;
  std::vector<int> final_states_; // can be empty
  std::vector<std::multimap<Symbol, int>> transition_function_;
};

// input/output stream operator
std::istream& operator>>(std::istream&, FiniteAutomaton&);
std::ostream& operator<<(std::ostream&, const FiniteAutomaton&);

#endif