/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 02: Turing Machine
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef TURING_MACHINE_SIMULATOR_H_
#define TURING_MACHINE_SIMULATOR_H_

#include <string>
#include <vector>

#include "tape.h"
#include "turing-machine.h"

// State and tapes of a machine that has stopped.
struct SimulationResult {
  bool is_accepted;
  std::string state;
  std::vector<Tape> tapes;
};

// Runs a machine until no transition can be applied.
class TuringMachineSimulator {
 public:
  explicit TuringMachineSimulator(const TuringMachine& machine)
      : machine_(machine) {}

  // Throws std::invalid_argument if the word is not over the input alphabet,
  // and std::runtime_error if the machine does not stop within the limit.
  SimulationResult run(const std::string& word) const;

 private:
  // Checks that every symbol of the word is in Σ.
  void requireInputWord(const std::string& word) const;
  // Tapes of the initial configuration.
  std::vector<Tape> createTapes(const std::string& word) const;

  const TuringMachine& machine_;
};

#endif
