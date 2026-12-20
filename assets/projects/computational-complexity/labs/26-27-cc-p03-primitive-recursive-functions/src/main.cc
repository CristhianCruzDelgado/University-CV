/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 03: Primitive Recursive Functions
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include <cstdlib>
#include <exception>
#include <iostream>

#include "arguments.h"
#include "arithmetic-functions.h"
#include "call-counter.h"

namespace {

constexpr const char* kHelp =
    "Computes power(x, y) as a primitive recursive function\n"
    "Usage: primitive-recursive-functions -x <n> -y <n>\n"
    "  -x     Base, a natural number\n"
    "  -y     Exponent, a natural number\n"
    "  -help  This message\n";

void printPower(Natural x, Natural y) {
  CallCounter counter;
  const Naturals result = PowerFunction().evaluate({x, y}, counter);
  std::cout << "power(" << x << ", " << y << ") = " << result.front()
            << "\nFunction calls: " << counter.getCalls() << "\n";
}

}  // namespace

int main(int argc, char* argv[]) {
  try {
    const Arguments arguments = parseArguments(argc, argv);
    if (arguments.help) {
      std::cout << kHelp;
      return EXIT_SUCCESS;
    }
    printPower(arguments.x, arguments.y);
  } catch (const std::exception& error) {
    std::cerr << "Error: " << error.what()
              << "\nUse -help to see the options\n";
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
