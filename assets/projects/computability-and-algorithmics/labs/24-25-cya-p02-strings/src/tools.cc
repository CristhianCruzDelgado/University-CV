/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 2: strings
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 19/09/2024
 * File tools.h: client program implementation file.
 */

#include "tools.h"

ProgramOptions parse_args(int argc, char* argv[]) {
  if (argc != 2 && argc != 4) throw BadArgs();
  if (std::string(argv[1]) == "--help") throw ShowHelp();

  ProgramOptions program_options;
  program_options.filein = std::ifstream(argv[1]);
  program_options.fileout = std::ofstream(argv[2]);
  if (!program_options.filein.is_open() || !program_options.fileout.is_open()) {
    throw BadArgs();
  }

  if (std::string(argv[3]) == "alphabet") program_options.opcode = 1;
  else if (std::string(argv[3]) == "length") program_options.opcode = 2;
  else if (std::string(argv[3]) == "reverse") program_options.opcode = 3;
  else if (std::string(argv[3]) == "prefixes") program_options.opcode = 4;
  else if (std::string(argv[3]) == "sufixes") program_options.opcode = 5;
  else throw BadArgs();

  return program_options;
}

void strings_operator(ProgramOptions& program_options) {
  String string;
  Alphabet alphabet;
  while (program_options.filein >> string >> alphabet) {
    switch (program_options.opcode) {
      case 1:
        program_options.fileout << alphabet << "\n";
        break;
      case 2:
        program_options.fileout << string.length() << "\n";
        break;
      case 3:
        program_options.fileout << string.reverse() << "\n";
        break;
      case 4:
        program_options.fileout << string.prefixes() << "\n";
        break;
      case 5:
        program_options.fileout << string.sufixes() << "\n";
        break;
      default: break;
    }
  }
}