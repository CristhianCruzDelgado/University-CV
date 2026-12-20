/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "pushdown-automaton-simulator.h"

#include <cstddef>
#include <set>
#include <stdexcept>
#include <utility>

namespace {

// Epsilon transitions can make the stack grow forever.
constexpr std::size_t kMaxConfigurations = 100000;

struct PendingConfiguration {
  std::size_t depth;
  Configuration configuration;
};

bool isAccepting(const Word& word, const Configuration& configuration) {
  return configuration.stack.empty() &&
         configuration.input_position == word.size();
}

}  // namespace

bool PushdownAutomatonSimulator::accepts(const Word& word) const {
  if (!word.isOver(automaton_.getInputAlphabet())) {
    throw std::invalid_argument("The word has symbols that are not in Σ");
  }
  observer_.onStart(word);
  std::set<Configuration> visited;
  std::vector<PendingConfiguration> pending{
      {0,
       {automaton_.getInitialState(), 0, {automaton_.getInitialStackSymbol()}}}};
  while (!pending.empty()) {
    const auto [depth, configuration] = std::move(pending.back());
    pending.pop_back();
    if (!visited.insert(configuration).second) {
      continue;
    }
    if (visited.size() > kMaxConfigurations) {
      throw std::runtime_error("Too many configurations: no answer was found");
    }
    const std::vector<Transition> applicable =
        findApplicable(word, configuration);
    observer_.onStep(depth, configuration, applicable);
    if (isAccepting(word, configuration)) {
      return true;
    }
    // Pushed in reverse order, so the first transition is explored first.
    for (auto it = applicable.rbegin(); it != applicable.rend(); ++it) {
      pending.push_back({depth + 1, configuration.apply(*it)});
    }
  }
  return false;
}

std::vector<Transition> PushdownAutomatonSimulator::findApplicable(
    const Word& word, const Configuration& configuration) const {
  if (configuration.stack.empty()) {
    return {};
  }
  const Symbol& stack_top = configuration.stack.back();
  std::vector<Transition> applicable;
  if (configuration.input_position < word.size()) {
    applicable = automaton_.getTransitions(
        configuration.state, word[configuration.input_position], stack_top);
  }
  const std::vector<Transition> epsilon_transitions = automaton_.getTransitions(
      configuration.state, Symbol::Epsilon(), stack_top);
  applicable.insert(applicable.end(), epsilon_transitions.begin(),
                    epsilon_transitions.end());
  return applicable;
}
