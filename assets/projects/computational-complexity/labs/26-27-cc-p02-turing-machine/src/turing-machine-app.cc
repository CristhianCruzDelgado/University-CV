/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 02: Turing Machine
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "turing-machine-app.h"

#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>

#include "turing-machine-reader.h"
#include "turing-machine-simulator.h"

namespace {

constexpr const char* kExitCommand = "exit";
constexpr const char* kPrompt =
    "\nWord to test (empty line for the empty word, 'exit' to quit)\n> ";

// Opens a file for reading or throws std::runtime_error.
std::ifstream openInputFile(const std::string& path) {
  std::ifstream file(path);
  if (!file) {
    throw std::runtime_error("Cannot open the file " + path);
  }
  return file;
}

// Reads the definition of the machine from its file.
TuringMachine loadMachine(const std::string& path) {
  std::ifstream file = openInputFile(path);
  return TuringMachineReader(file).read();
}

// Shows whether the machine accepts, the state where it stopped and its tapes.
void printResult(const std::string& word, const SimulationResult& result) {
  std::cout << "\"" << word << "\": "
            << (result.is_accepted ? "accepted" : "rejected") << " in "
            << result.state << "\n";
  int number = 1;
  for (const Tape& tape : result.tapes) {
    std::cout << "  Tape " << number++ << ": " << tape << "\n";
  }
}

}  // namespace

TuringMachineApp::TuringMachineApp(const Arguments& arguments)
    : arguments_(arguments), machine_(loadMachine(arguments.config_path)) {}

void TuringMachineApp::run() const {
  std::cout << machine_;
  if (arguments_.input_path) {
    std::ifstream words = openInputFile(*arguments_.input_path);
    testWords(words, false);
  } else {
    testWords(std::cin, true);
  }
}

void TuringMachineApp::testWords(std::istream& words,
                                 bool is_interactive) const {
  std::string line;
  while (true) {
    if (is_interactive) {
      std::cout << kPrompt;
    }
    if (!std::getline(words, line) || (is_interactive && line == kExitCommand)) {
      return;
    }
    testWord(line);
  }
}

// A wrong word is reported and does not stop the session.
void TuringMachineApp::testWord(const std::string& word) const {
  try {
    printResult(word, TuringMachineSimulator(machine_).run(word));
  } catch (const std::exception& error) {
    std::cout << "\"" << word << "\": " << error.what() << "\n";
  }
}
