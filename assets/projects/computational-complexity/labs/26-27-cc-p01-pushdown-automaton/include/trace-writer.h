/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef TRACE_WRITER_H_
#define TRACE_WRITER_H_

#include <ostream>

#include "simulation-observer.h"

// Writes a table with one row for each configuration of the simulation.
class TraceWriter : public SimulationObserver {
 public:
  explicit TraceWriter(std::ostream& output) : output_(output) {}
  void onStart(const Word& word) override;
  void onStep(std::size_t depth,
              const Configuration& configuration,
              const std::vector<Transition>& applicable) override;

 private:
  std::ostream& output_;
  Word word_;
};

#endif
