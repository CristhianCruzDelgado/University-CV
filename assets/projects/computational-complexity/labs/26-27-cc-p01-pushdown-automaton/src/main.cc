/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include <cstdlib>
#include <exception>
#include <iostream>

#include "arguments.h"
#include "pushdown-automaton-app.h"

namespace {

constexpr const char* kHelp =
    "Simulator of a pushdown automaton that accepts by empty stack\n"
    "Usage: pushdown-automaton -config <file> -trace <y|n> "
    "[-in <file>] [-out <file>]\n"
    "  -config  Definition of the automaton\n"
    "  -trace   Whether the trace is written\n"
    "  -in      Words to test, one per line (default: keyboard)\n"
    "  -out     File for the trace (default: screen)\n"
    "  -help    This message\n";

}  // namespace

int main(int argc, char* argv[]) {
  try {
    const Arguments arguments = parseArguments(argc, argv);
    if (arguments.help) {
      std::cout << kHelp;
      return EXIT_SUCCESS;
    }
    PushdownAutomatonApp(arguments).run();
  } catch (const std::exception& error) {
    std::cerr << "Error: " << error.what()
              << "\nUse -help to see the options\n";
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
