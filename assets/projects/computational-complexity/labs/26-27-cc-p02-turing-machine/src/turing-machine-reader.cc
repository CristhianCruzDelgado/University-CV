/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 02: Turing Machine
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "turing-machine-reader.h"

#include <sstream>
#include <stdexcept>

namespace {

constexpr char kCommentMark = '#';
constexpr const char* kBlanks = " \t\r";

// Splits a line with the names of the states, separated by blanks.
std::set<std::string> splitStates(const std::string& line) {
  std::istringstream fields(line);
  std::set<std::string> states;
  std::string state;
  while (fields >> state) {
    states.insert(state);
  }
  return states;
}

// Reads the next field of a transition. The type of the field decides whether
// it is the name of a state or a single character.
template <typename Field>
Field parseField(std::istringstream& fields) {
  Field field;
  if (!(fields >> field)) {
    throw std::invalid_argument("Invalid file: malformed transition: " +
                                fields.str());
  }
  return field;
}

// Reads the symbols under the heads, one for each tape.
std::vector<Symbol> parseSymbols(std::istringstream& fields,
                                 std::size_t count) {
  std::vector<Symbol> symbols;
  for (std::size_t i = 0; i < count; ++i) {
    symbols.push_back(Symbol(parseField<char>(fields)));
  }
  return symbols;
}

// Reads what the machine does on each tape: the pairs written symbol and
// movement, one after the other.
std::vector<TapeAction> parseActions(std::istringstream& fields,
                                     std::size_t count) {
  std::vector<TapeAction> actions;
  for (std::size_t i = 0; i < count; ++i) {
    const Symbol written(parseField<char>(fields));
    actions.push_back({written, parseMovement(parseField<char>(fields))});
  }
  return actions;
}

// Format with k tapes: q r1 ... rk q' w1 m1 ... wk mk. Each tape has its own
// pair (written symbol, movement), as in δ: Q x Γ^k -> Q x (Γ x {L, R, S})^k.
Transition parseTransition(const std::string& line,
                           std::size_t number_of_tapes) {
  std::istringstream fields(line);
  const auto state = parseField<std::string>(fields);
  const std::vector<Symbol> read = parseSymbols(fields, number_of_tapes);
  const auto next_state = parseField<std::string>(fields);
  const std::vector<TapeAction> actions = parseActions(fields, number_of_tapes);
  std::string extra;
  if (fields >> extra) {
    throw std::invalid_argument("Invalid file: malformed transition: " + line);
  }
  return {state, read, next_state, actions};
}

}  // namespace

// The elements appear in the file in this fixed order.
TuringMachine TuringMachineReader::read() {
  const std::set<std::string> states = readStates();
  const Alphabet input_alphabet(requireLine("input alphabet"));
  const Alphabet tape_alphabet(requireLine("tape alphabet"));
  const std::string initial_state = readState();
  const Symbol blank = readBlank();
  const std::set<std::string> final_states = readFinalStates();
  const std::size_t number_of_tapes = readNumberOfTapes();
  return TuringMachine(TuringMachine::Definition{
      states, input_alphabet, tape_alphabet, initial_state, blank,
      final_states, number_of_tapes, readTransitions(number_of_tapes)});
}

bool TuringMachineReader::nextLine(std::string& line) {
  while (std::getline(input_, line)) {
    const std::size_t start = line.find_first_not_of(kBlanks);
    if (start != std::string::npos && line[start] != kCommentMark) {
      return true;
    }
  }
  return false;
}

std::string TuringMachineReader::requireLine(const std::string& element) {
  std::string line;
  if (!nextLine(line)) {
    throw std::invalid_argument("Invalid file: missing " + element);
  }
  return line;
}

std::set<std::string> TuringMachineReader::readStates() {
  return splitStates(requireLine("set of states"));
}

// F can be empty, so a blank line is a valid value here.
std::set<std::string> TuringMachineReader::readFinalStates() {
  std::string line;
  if (!std::getline(input_, line)) {
    throw std::invalid_argument("Invalid file: missing final states");
  }
  return splitStates(line);
}

std::string TuringMachineReader::readState() {
  std::istringstream line(requireLine("initial state"));
  std::string state;
  line >> state;
  return state;
}

Symbol TuringMachineReader::readBlank() {
  std::istringstream line(requireLine("blank symbol"));
  char character;
  line >> character;
  return Symbol(character);
}

// It is read as a signed integer so that a negative number is detected.
std::size_t TuringMachineReader::readNumberOfTapes() {
  const std::string text = requireLine("number of tapes");
  std::istringstream line(text);
  int number_of_tapes;
  if (!(line >> number_of_tapes) || number_of_tapes < 1) {
    throw std::invalid_argument("Invalid file: wrong number of tapes: " + text);
  }
  return static_cast<std::size_t>(number_of_tapes);
}

// The transitions are the last element, so they take the rest of the file.
std::vector<Transition> TuringMachineReader::readTransitions(
    std::size_t number_of_tapes) {
  std::vector<Transition> transitions;
  std::string line;
  while (nextLine(line)) {
    transitions.push_back(parseTransition(line, number_of_tapes));
  }
  return transitions;
}
