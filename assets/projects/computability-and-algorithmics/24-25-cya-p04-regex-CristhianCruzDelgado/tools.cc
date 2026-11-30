/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 4: regex
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 29/09/2024
 * File tools.cc: client program implementation file.
 */

#include "tools.h"

std::pair<std::string, std::string> parse_args(int argc, char* argv[]) {
  if (argc == 2) if (std::string(argv[1]) == "--help") throw ShowHelp();
  if (argc != 3) throw BadArgs();

  std::pair<std::string, std::string> files;
  files.first = std::string(argv[1]);
  files.second = std::string(argv[2]);

  return files;
}

void analyzer(std::pair<std::string, std::string>& files) {
  std::ifstream filein(files.first);
  std::ofstream fileout(files.second);
  if (!filein.is_open() || !fileout.is_open()) throw BadArgs();

  Scheme scheme(files.first);
  filein >> scheme;
  fileout << scheme;

  filein.close();
  fileout.close();
}