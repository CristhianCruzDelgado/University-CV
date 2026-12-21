/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Artificial Intelligence
 * Year: 3rd
 * Lab 1: uninformed search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 24/09/2025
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
#include <queue>
#include <stack>
#include <string>
#include <vector>

struct ProgramOptions {
  bool search;
  int start_node;
  int goal_node;
  std::ifstream input;
  std::ofstream output;
};

ProgramOptions parse_args(int argc, char* argv[]);

Matrix read_input(ProgramOptions&);

void execute_search(ProgramOptions&, const Matrix&);

std::vector<Node> BFS(ProgramOptions&, const Matrix&);

std::vector<Node> DFS(ProgramOptions&, const Matrix&);

void print_iteration(std::ofstream&, unsigned, std::vector<Node>&, std::vector<Node>&);

void print_vector(std::ofstream&, const std::vector<Node>&);

#endif