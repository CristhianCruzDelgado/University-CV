/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 02: Turing Machine
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "arguments.h"

#include <stdexcept>

Arguments parseArguments(int argc, char* argv[]) {
  Arguments arguments;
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
    } else if (option == "-in") {
      arguments.input_path = value;
    } else {
      throw std::invalid_argument("Unknown option: " + option);
    }
  }
  if (arguments.config_path.empty()) {
    throw std::invalid_argument("-config is required");
  }
  return arguments;
}
