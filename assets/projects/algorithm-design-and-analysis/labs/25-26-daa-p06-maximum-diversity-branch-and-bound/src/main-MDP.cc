/**
 * Universidad de La Laguna ULL
 * Degree: Computer Engineering
 * Signature: Design and Analysis of Algorithms
 * Practice 06: Maximum Diversity Problem
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "../include/algorithm-branch-and-bound.h"
#include "../include/algorithm-brute-force.h"
#include "../include/algorithm-greedy.h"
#include "../include/instance.h"
#include "../include/loader-MDP.h"
#include "../include/solution.h"

#include <iostream>
#include <stdexcept>
#include <string>

const char* HELP_MESSAGE = 
"Help: This program find the subset of nodes of size m with maximum diversity\
\nTry:\
\n./maximum-diversity-problem-solver\
\n    [../instances/max_div_[15|20|30]_[2|3].txt -m <m>]         ~ Run\
\n    [-h|--help]                                                    ~ Help\
\n    [-v|--version]                                                 ~ Version\
\n";

const char* VERSION = "Maximum Diversity Problem Solver Version 1.1.0\n";

void solveMDP(const char*, const char*);

int main(int argc, char* argv[]) {
  try {
    if (argc == 2) {
      if (std::string(argv[1]) == "-h" || std::string(argv[1]) == "--help") {
        std::cout << HELP_MESSAGE; 
        return 0;
      } else if (std::string(argv[1]) == "-v" || std::string(argv[1]) == "--version") {
        std::cout << VERSION;
        return 0;
      } else {
        throw std::invalid_argument("Invalid argument");
      }
    } else if (argc == 4) {
      if (std::string(argv[2]) == "-m") {
        solveMDP(argv[1], argv[3]);
      } else {
        throw std::invalid_argument("Invalid argument");
      }      
    } else {
      throw std::invalid_argument("Invalid number of arguments");
    }
  } catch (const std::exception& e) {
    std::cerr << "\nError: " << e.what() << "\n\n";
    return 1;
  } catch (...) {
    std::cerr << "\nError: ???\n\n";
    return 2;
  }
  return 0;
}

void solveMDP(const char* filename, const char* subset_size) {
  Instance* instance = nullptr;
  Solution* greedy_solution = nullptr;
  Solution* brute_force_solution = nullptr;
  Solution* branch_and_bound_solution = nullptr;
  try {
    const LoaderMDP loader;
    instance = loader.load(filename);

    const int m = std::stoi(std::string(subset_size));

    instance->setAlgorithm(new AlgorithmGreedy(m));
    greedy_solution = instance->solve();
    greedy_solution->print();

    instance->setAlgorithm(new AlgorithmBruteForce(m));
    brute_force_solution = instance->solve();
    brute_force_solution->print();

    instance->setAlgorithm(new AlgorithmBranchAndBound(
      m,
      greedy_solution->objectiveFunction(), 
      brute_force_solution->objectiveFunction()
    ));
    branch_and_bound_solution = instance->solve();
    if (branch_and_bound_solution->objectiveFunction() == 0) {
      branch_and_bound_solution = greedy_solution;
    }
    branch_and_bound_solution->print();
    
  } catch (...) {
    delete instance;
    delete greedy_solution;
    delete brute_force_solution;
    delete branch_and_bound_solution;
    throw;
  } 
  delete instance;
  delete greedy_solution;
  delete brute_force_solution;
  delete branch_and_bound_solution;
}
