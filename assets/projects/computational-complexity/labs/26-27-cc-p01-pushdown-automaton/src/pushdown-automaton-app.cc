/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "pushdown-automaton-app.h"

#include <iostream>
#include <stdexcept>
#include <string>

#include "pushdown-automaton-reader.h"
#include "pushdown-automaton-simulator.h"
#include "trace-writer.h"

namespace {

constexpr const char* kExitCommand = "exit";
constexpr const char* kPrompt =
    "\nWord to test (empty line for the empty word, 'exit' to quit)\n> ";

std::ifstream openInputFile(const std::string& path) {
  std::ifstream file(path);
  if (!file) {
    throw std::runtime_error("Cannot open the file " + path);
  }
  return file;
}

PushdownAutomaton loadAutomaton(const std::string& path) {
  std::ifstream file = openInputFile(path);
  return PushdownAutomatonReader(file).read();
}

}  // namespace

PushdownAutomatonApp::PushdownAutomatonApp(const Arguments& arguments)
    : arguments_(arguments), automaton_(loadAutomaton(arguments.config_path)) {
  if (!arguments_.trace) {
    observer_ = std::make_unique<SilentObserver>();
  } else if (!arguments_.output_path) {
    observer_ = std::make_unique<TraceWriter>(std::cout);
  } else {
    trace_file_.open(*arguments_.output_path);
    if (!trace_file_) {
      throw std::runtime_error("Cannot write the file " +
                               *arguments_.output_path);
    }
    observer_ = std::make_unique<TraceWriter>(trace_file_);
  }
}

void PushdownAutomatonApp::run() {
  std::cout << automaton_;
  if (arguments_.input_path) {
    std::ifstream words = openInputFile(*arguments_.input_path);
    testWords(words, false);
  } else {
    testWords(std::cin, true);
  }
}

void PushdownAutomatonApp::testWords(std::istream& words,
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
void PushdownAutomatonApp::testWord(const std::string& text) const {
  try {
    const Word word(text);
    const PushdownAutomatonSimulator simulator(automaton_, *observer_);
    const bool is_accepted = simulator.accepts(word);
    std::cout << word << (is_accepted ? " ∈ L\n" : " ∉ L\n");
  } catch (const std::exception& error) {
    std::cout << text << ": " << error.what() << "\n";
  }
}
