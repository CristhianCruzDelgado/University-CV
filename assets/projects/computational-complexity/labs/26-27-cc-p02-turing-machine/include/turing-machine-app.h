/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 02: Turing Machine
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef TURING_MACHINE_APP_H_
#define TURING_MACHINE_APP_H_

#include <istream>
#include <string>

#include "arguments.h"
#include "turing-machine.h"

// Connects the files and the console with the simulator.
class TuringMachineApp {
 public:
  // Loads the machine. Throws if the file is missing or not valid.
  explicit TuringMachineApp(const Arguments& arguments);
  // Shows the machine and tests the words of the file or of the keyboard.
  void run() const;

 private:
  // Tests one word for each line until the end of the input.
  void testWords(std::istream& words, bool is_interactive) const;
  // Runs the machine on a word and shows the result.
  void testWord(const std::string& word) const;

  Arguments arguments_;
  TuringMachine machine_;
};

#endif
