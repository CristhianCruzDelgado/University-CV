/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 03: Primitive Recursive Functions
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "arguments.h"

#include <optional>
#include <stdexcept>
#include <string>

namespace {

Natural parseNatural(const std::string& text) {
  const bool has_only_digits =
      !text.empty() &&
      text.find_first_not_of("0123456789") == std::string::npos;
  if (!has_only_digits) {
    throw std::invalid_argument("Not a natural number: " + text);
  }
  try {
    return std::stoul(text);
  } catch (const std::out_of_range&) {
    throw std::invalid_argument("The number is too large: " + text);
  }
}

}  // namespace

Arguments parseArguments(int argc, char* argv[]) {
  std::optional<Natural> x;
  std::optional<Natural> y;
  for (int i = 1; i < argc; ++i) {
    const std::string option = argv[i];
    if (option == "-help") {
      return {true, 0, 0};
    }
    if (i + 1 == argc) {
      throw std::invalid_argument("Unknown option or missing value: " + option);
    }
    const std::string value = argv[++i];
    if (option == "-x") {
      x = parseNatural(value);
    } else if (option == "-y") {
      y = parseNatural(value);
    } else {
      throw std::invalid_argument("Unknown option: " + option);
    }
  }
  if (!x || !y) {
    throw std::invalid_argument("-x and -y are required");
  }
  return {false, *x, *y};
}
