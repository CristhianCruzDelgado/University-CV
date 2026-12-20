/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 01: Pushdown Automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef ARGUMENTS_H_
#define ARGUMENTS_H_

#include <optional>
#include <string>

// Options of the command line.
struct Arguments {
  bool help = false;
  bool trace = false;
  std::string config_path;
  std::optional<std::string> input_path;
  std::optional<std::string> output_path;
};

// Throws std::invalid_argument if an option is unknown, missing or malformed.
Arguments parseArguments(int argc, char* argv[]);

#endif
