/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 6: finite automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 16/10/2024
 * File tools.h: declaration file.
 */

#include "finite_automaton.h"
#include "string.h"

#include <fstream>
#include <iostream>
#include <string>

struct ProgramOptions {
  std::ifstream input_fa;
  std::fstream input_txt;
};

ProgramOptions parse_args(int, char* argv[]);

void finite_automaton_simulator(ProgramOptions&);