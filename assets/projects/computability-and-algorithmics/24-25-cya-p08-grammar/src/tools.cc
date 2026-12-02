/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 8: grammar to CNF
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 30/10/2024
 * File tools.cc: client program implementation file.
 */

#include "tools.h"

ProgramOptions parse_args(int argc, char* argv[]) {
  if (argc == 2) if (std::string(argv[1]) == "--help") throw ShowHelp();
  if (argc != 3) throw BadArgs();
  ProgramOptions files;
  files.input_gra = std::ifstream(argv[1]);
  files.output_gra = std::ofstream(argv[2]);
  if (!files.input_gra.is_open() || !files.output_gra.is_open()) throw BadArgs();
  return files;
}