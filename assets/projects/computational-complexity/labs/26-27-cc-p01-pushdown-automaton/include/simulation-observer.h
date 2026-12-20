/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef SIMULATION_OBSERVER_H_
#define SIMULATION_OBSERVER_H_

#include <cstddef>
#include <vector>

#include "configuration.h"
#include "transition.h"
#include "word.h"

// Receives each step of a simulation, so that the simulator does not know
// whether a trace is shown or where.
class SimulationObserver {
 public:
  virtual ~SimulationObserver() = default;
  virtual void onStart(const Word& word) = 0;
  virtual void onStep(std::size_t depth,
                      const Configuration& configuration,
                      const std::vector<Transition>& applicable) = 0;
};

class SilentObserver : public SimulationObserver {
 public:
  void onStart(const Word&) override {}
  void onStep(std::size_t, const Configuration&,
              const std::vector<Transition>&) override {}
};

#endif
