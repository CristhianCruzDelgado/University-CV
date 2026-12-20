/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "arguments.h"

#include <stdexcept>

namespace {

bool parseYesOrNo(const std::string& value) {
  if (value != "y" && value != "n") {
    throw std::invalid_argument("-trace expects 'y' or 'n', not " + value);
  }
  return value == "y";
}

}  // namespace

Arguments parseArguments(int argc, char* argv[]) {
  Arguments arguments;
  bool has_trace = false;
  for (int i = 1; i < argc; ++i) {
    const std::string option = argv[i];
    if (option == "-help") {
      arguments.help = true;
      return arguments;
    }
    if (i + 1 == argc) {
      throw std::invalid_argument("Unknown option or missing value: " + option);
    }
    const std::string value = argv[++i];
    if (option == "-config") {
      arguments.config_path = value;
    } else if (option == "-trace") {
      arguments.trace = parseYesOrNo(value);
      has_trace = true;
    } else if (option == "-in") {
      arguments.input_path = value;
    } else if (option == "-out") {
      arguments.output_path = value;
    } else {
      throw std::invalid_argument("Unknown option: " + option);
    }
  }
  if (arguments.config_path.empty() || !has_trace) {
    throw std::invalid_argument("-config and -trace are required");
  }
  return arguments;
}
