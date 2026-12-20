/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef PUSHDOWN_AUTOMATON_READER_H_
#define PUSHDOWN_AUTOMATON_READER_H_

#include <istream>
#include <set>
#include <string>
#include <vector>

#include "pushdown-automaton.h"
#include "symbol.h"
#include "transition.h"

// Parses the text format of the assignment. It only checks the syntax: the
// restrictions of the formal definition belong to PushdownAutomaton.
class PushdownAutomatonReader {
 public:
  explicit PushdownAutomatonReader(std::istream& input) : input_(input) {}
  PushdownAutomaton read();

 private:
  // Reads the next line that is neither blank nor a comment.
  bool nextLine(std::string& line);
  std::string requireLine(const std::string& element);
  std::set<std::string> readStates();
  std::string readState();
  Symbol readSymbol();
  std::vector<Transition> readTransitions();
  Transition parseTransition(const std::string& line) const;

  std::istream& input_;
};

#endif
