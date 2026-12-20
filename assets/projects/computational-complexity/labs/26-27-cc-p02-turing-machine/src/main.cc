/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 02: Turing Machine
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include <cstdlib>
#include <exception>
#include <iostream>

#include "arguments.h"
#include "turing-machine-app.h"

namespace {

constexpr const char* kHelp =
    "Simulator of a deterministic multitape Turing machine\n"
    "Usage: turing-machine -config <file> [-in <file>]\n"
    "  -config  Definition of the machine\n"
    "  -in      Words to test, one per line (default: keyboard)\n"
    "  -help    This message\n";

}  // namespace

int main(int argc, char* argv[]) {
  try {
    const Arguments arguments = parseArguments(argc, argv);
    if (arguments.help) {
      std::cout << kHelp;
      return EXIT_SUCCESS;
    }
    TuringMachineApp(arguments).run();
  } catch (const std::exception& error) {
    std::cerr << "Error: " << error.what()
              << "\nUse -help to see the options\n";
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
