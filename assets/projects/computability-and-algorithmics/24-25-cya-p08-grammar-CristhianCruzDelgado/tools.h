/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 8: grammar to CNF
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 30/10/2024
 * File tools.h: client program declaration file.
 */

#ifndef TOOLS_H_
#define TOOLS_H_

#include "grammar.h"
#include "MyException.h"

#include <fstream>
#include <iostream>
#include <string>

struct ProgramOptions {
  std::ifstream input_gra;
  std::ofstream output_gra;
};

ProgramOptions parse_args(int, char* argv[]);

#endif