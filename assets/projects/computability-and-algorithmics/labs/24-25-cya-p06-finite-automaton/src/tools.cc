/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 6: finite automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 16/10/2024
 * File tools.cc: implementation file.
 */

#include "tools.h"

ProgramOptions parse_args(int argc, char* argv[]) {
  if (argc == 2) if (std::string(argv[1]) == "--help") throw ShowHelp();
  if (argc != 3) throw BadArgs();
  ProgramOptions files;
  files.input_fa = std::ifstream(argv[1]);
  files.input_txt = std::fstream(argv[2]);
  if (!files.input_fa.is_open() || !files.input_txt.is_open()) throw BadArgs();
  return files;
}

void finite_automaton_simulator(ProgramOptions& files) {
  FiniteAutomaton finite_automaton;
  files.input_fa >> finite_automaton;
  std::cout << finite_automaton;
  files.input_fa.close();

  String string;
  std::vector<String> all_strings;
  while (files.input_txt >> string) all_strings.push_back(string);
  files.input_txt.close();

  files.input_txt.open("data/input.txt");
  std::cout << "Input.txt:\n";
  for (String string : all_strings) {
    files.input_txt << string;
    std::cout << string << "\n";
    if (finite_automaton.is_accepted(string)) files.input_txt << "--- Accepted";
    else files.input_txt << " --- Rejected";
    files.input_txt << "\n";
  }
  files.input_txt.close();
}