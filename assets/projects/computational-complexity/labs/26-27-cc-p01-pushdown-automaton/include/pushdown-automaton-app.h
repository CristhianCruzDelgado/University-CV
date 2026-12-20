/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef PUSHDOWN_AUTOMATON_APP_H_
#define PUSHDOWN_AUTOMATON_APP_H_

#include <fstream>
#include <istream>
#include <memory>

#include "arguments.h"
#include "pushdown-automaton.h"
#include "simulation-observer.h"

// Connects the files and the console with the simulator.
class PushdownAutomatonApp {
 public:
  explicit PushdownAutomatonApp(const Arguments& arguments);
  void run();

 private:
  void testWords(std::istream& words, bool is_interactive) const;
  void testWord(const std::string& text) const;

  Arguments arguments_;
  PushdownAutomaton automaton_;
  std::ofstream trace_file_;
  std::unique_ptr<SimulationObserver> observer_;
};

#endif
