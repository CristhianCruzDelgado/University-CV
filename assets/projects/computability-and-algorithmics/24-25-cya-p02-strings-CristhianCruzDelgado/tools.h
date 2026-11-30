/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 2: strings
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 19/09/2024
 * File tools.h: client program declaration file.
 */

#ifndef TOOLS_H_
#define TOOLS_H_

#include "alphabet.h"
#include "language.h"
#include "string.h"
#include "symbol.h"
#include "MyException.h"

#include <fstream>
#include <iostream>

struct ProgramOptions {
  std::ifstream filein;
  std::ofstream fileout;
  unsigned opcode;
};

ProgramOptions parse_args(int argc, char* argv[]);

void strings_operator(ProgramOptions&);

#endif