/**
 * Universidad de La Laguna ULL
 * Degree: Computer Engineering
 * Signature: Design and Analysis of Algorithms
 * Practice 06: Maximum Diversity Problem
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef TABLE1_H_
#define TABLE1_H_

#include <filesystem>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#define RESET   "\033[0m"
#define BOLD    "\033[1m"

class SolutionMDP;

class Table1 {
 public:
  Table1(const SolutionMDP*);
  ~Table1() = default;
  void displayOnConsole() const;

 private:
  const SolutionMDP* solution_;
};

#endif
