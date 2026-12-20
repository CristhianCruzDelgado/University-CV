/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 02: Turing Machine
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "turing-machine-simulator.h"

#include <cstddef>
#include <stdexcept>

#include "transition.h"

namespace {

// A machine may never stop, which cannot be decided in general.
constexpr int kMaxSteps = 1000000;

// Symbols under the heads, which select the transition.
std::vector<Symbol> readTapes(const std::vector<Tape>& tapes) {
  std::vector<Symbol> symbols;
  for (const Tape& tape : tapes) {
    symbols.push_back(tape.read());
  }
  return symbols;
}

// Writes and moves on every tape within the same step.
void applyActions(const std::vector<TapeAction>& actions,
                  std::vector<Tape>& tapes) {
  for (std::size_t i = 0; i < tapes.size(); ++i) {
    tapes[i].write(actions[i].write);
    tapes[i].move(actions[i].movement);
  }
}

}  // namespace

// The machine only stops when δ is undefined, as the assignment asks. Reaching
// a final state does not stop it.
SimulationResult TuringMachineSimulator::run(const std::string& word) const {
  requireInputWord(word);
  std::vector<Tape> tapes = createTapes(word);
  std::string state = machine_.getInitialState();
  for (int step = 0; step < kMaxSteps; ++step) {
    const Transition* transition =
        machine_.findTransition(state, readTapes(tapes));
    if (transition == nullptr) {
      return {machine_.isFinal(state), state, tapes};
    }
    applyActions(transition->actions, tapes);
    state = transition->next_state;
  }
  throw std::runtime_error("The machine did not stop after " +
                           std::to_string(kMaxSteps) + " steps");
}

void TuringMachineSimulator::requireInputWord(const std::string& word) const {
  for (char character : word) {
    if (!machine_.getInputAlphabet().includes(Symbol(character))) {
      throw std::invalid_argument(std::string("The symbol ") + character +
                                  " is not in Σ");
    }
  }
}

// The word is written on the first tape and the other tapes are blank.
std::vector<Tape> TuringMachineSimulator::createTapes(
    const std::string& word) const {
  std::vector<Tape> tapes(machine_.getNumberOfTapes(),
                          Tape(machine_.getBlank(), ""));
  tapes.front() = Tape(machine_.getBlank(), word);
  return tapes;
}
