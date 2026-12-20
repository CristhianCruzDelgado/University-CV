/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "pushdown-automaton-reader.h"

#include <sstream>
#include <stdexcept>

namespace {

constexpr char kCommentMark = '#';
constexpr const char* kBlanks = " \t\r";

}  // namespace

PushdownAutomaton PushdownAutomatonReader::read() {
  // The members of a braced list are evaluated in order, as in the file.
  return PushdownAutomaton(PushdownAutomaton::Definition{
      readStates(),
      Alphabet(requireLine("input alphabet")),
      Alphabet(requireLine("stack alphabet")),
      readState(),
      readSymbol(),
      readTransitions()});
}

bool PushdownAutomatonReader::nextLine(std::string& line) {
  while (std::getline(input_, line)) {
    const std::size_t start = line.find_first_not_of(kBlanks);
    if (start != std::string::npos && line[start] != kCommentMark) {
      return true;
    }
  }
  return false;
}

std::string PushdownAutomatonReader::requireLine(const std::string& element) {
  std::string line;
  if (!nextLine(line)) {
    throw std::invalid_argument("Invalid file: missing " + element);
  }
  return line;
}

std::set<std::string> PushdownAutomatonReader::readStates() {
  std::istringstream line(requireLine("set of states"));
  std::set<std::string> states;
  std::string state;
  while (line >> state) {
    states.insert(state);
  }
  return states;
}

std::string PushdownAutomatonReader::readState() {
  std::istringstream line(requireLine("initial state"));
  std::string state;
  line >> state;
  return state;
}

Symbol PushdownAutomatonReader::readSymbol() {
  std::istringstream line(requireLine("initial stack symbol"));
  char character;
  line >> character;
  return Symbol(character);
}

std::vector<Transition> PushdownAutomatonReader::readTransitions() {
  std::vector<Transition> transitions;
  std::string line;
  while (nextLine(line)) {
    transitions.push_back(parseTransition(line));
  }
  return transitions;
}

Transition PushdownAutomatonReader::parseTransition(
    const std::string& line) const {
  std::istringstream fields(line);
  std::string state;
  char input;
  char stack_top;
  std::string next_state;
  std::string push;
  std::string extra;
  if (!(fields >> state >> input >> stack_top >> next_state >> push) ||
      fields >> extra) {
    throw std::invalid_argument("Invalid file: malformed transition: " + line);
  }
  return {state, Symbol(input), Symbol(stack_top), next_state, Word(push)};
}
