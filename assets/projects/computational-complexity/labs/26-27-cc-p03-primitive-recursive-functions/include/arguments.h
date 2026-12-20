/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 03: Primitive Recursive Functions
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef ARGUMENTS_H_
#define ARGUMENTS_H_

#include "primitive-recursive-function.h"

// Options of the command line.
struct Arguments {
  bool help = false;
  Natural x = 0;
  Natural y = 0;
};

// Throws std::invalid_argument if an option is unknown, missing or malformed.
Arguments parseArguments(int argc, char* argv[]);

#endif
