/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "trace-writer.h"

#include <iomanip>
#include <sstream>
#include <string>

namespace {

constexpr int kDepthWidth = 7;
constexpr int kColumnWidth = 16;

template <typename Printable>
std::string toText(const Printable& printable) {
  std::ostringstream text;
  text << printable;
  return text.str();
}

std::string stackToText(const std::vector<Symbol>& stack) {
  if (stack.empty()) {
    return toText(Symbol::Epsilon());
  }
  std::ostringstream text;
  for (auto symbol = stack.rbegin(); symbol != stack.rend(); ++symbol) {
    text << *symbol;
  }
  return text.str();
}

}  // namespace

void TraceWriter::onStart(const Word& word) {
  word_ = word;
  output_ << "\nTrace of " << word << "\n" << std::left
          << std::setw(kDepthWidth) << "Depth"
          << std::setw(kColumnWidth) << "State"
          << std::setw(kColumnWidth) << "Input left"
          << std::setw(kColumnWidth) << "Stack"
          << "Applicable transitions\n";
}

void TraceWriter::onStep(std::size_t depth,
                         const Configuration& configuration,
                         const std::vector<Transition>& applicable) {
  const std::string input_left =
      toText(word_.suffixFrom(configuration.input_position));
  output_ << std::left << std::setw(kDepthWidth) << depth
          << std::setw(kColumnWidth) << configuration.state
          << std::setw(kColumnWidth) << input_left
          << std::setw(kColumnWidth) << stackToText(configuration.stack);
  const char* separator = "";
  for (const Transition& transition : applicable) {
    output_ << separator << transition;
    separator = "  ";
  }
  output_ << "\n";
}
