/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Artificial Intelligence
 * Year: 3rd
 * Lab 2: informed search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 08/10/2025
 * File tools.h: client program declaration file.
 */

#ifndef TOOLS_H_
#define TOOLS_H_

#include "matrix.h"
#include "node.h"
#include "MyException.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <stack>
#include <vector>

struct ProgramOptions {
  std::ifstream input_file;
  std::ofstream output_file;
  double zero_probability;
  double one_probability;
  int one_proportion;
  int n_max_retries;
};

struct ProgramResults {
  int iteration;
  int m;
  int n;
  Position entry;
  Position exit;
  std::vector<Node> path;
  int cost;
  int n_generated_nodes;
  std::vector<Node> generated_nodes;
  int n_inspected_nodes;
  std::vector<Node> inspected_nodes;
  int n_retries;
  double one_proportion;
};

ProgramOptions parse_args(int argc, char* argv[]);

Matrix read_maze(ProgramOptions&);

void static_search(ProgramOptions&, Matrix&);

void dynamic_search(ProgramOptions&, Matrix&);

ProgramResults a_star(Matrix&, const Position&, const Position&);

void print_results(ProgramOptions&, Matrix&, ProgramResults&);

#endif