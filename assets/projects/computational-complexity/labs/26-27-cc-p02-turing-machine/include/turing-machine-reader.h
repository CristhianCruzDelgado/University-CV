/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 02: Turing Machine
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef TURING_MACHINE_READER_H_
#define TURING_MACHINE_READER_H_

#include <cstddef>
#include <istream>
#include <set>
#include <string>
#include <vector>

#include "symbol.h"
#include "transition.h"
#include "turing-machine.h"

// Parses the text format of the assignment. It only checks the syntax: the
// restrictions of the formal definition belong to TuringMachine.
class TuringMachineReader {
 public:
  explicit TuringMachineReader(std::istream& input) : input_(input) {}
  // Throws std::invalid_argument if an element is missing or malformed, or if
  // the machine it describes is not valid.
  TuringMachine read();

 private:
  // Reads the next line that is neither blank nor a comment.
  bool nextLine(std::string& line);
  // Same as nextLine, but the element must be present.
  std::string requireLine(const std::string& element);
  // One function for each element of the definition.
  std::set<std::string> readStates();
  std::set<std::string> readFinalStates();
  std::string readState();
  Symbol readBlank();
  std::size_t readNumberOfTapes();
  std::vector<Transition> readTransitions(std::size_t number_of_tapes);

  std::istream& input_;
};

#endif
