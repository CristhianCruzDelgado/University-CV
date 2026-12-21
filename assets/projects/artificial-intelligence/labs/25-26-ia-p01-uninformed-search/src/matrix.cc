/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Artificial Intelligence
 * Year: 3rd
 * Lab 1: uninformed search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 26/09/2025
 * File matrix.cc: implementation file.
 */

#include "matrix.h"

Matrix::Matrix() {}

Matrix::~Matrix() {}

const std::vector<std::vector<double>>& Matrix::get_matrix() const { return matrix_; }

const int& Matrix::get_n_nodes() const { return n_nodes_; }

const int& Matrix::get_n_edges() const { return n_edges_; }

void Matrix::set_matrix(const std::vector<std::vector<double>>& matrix) { matrix_ = matrix; }

void Matrix::set_n_nodes(const int& n_nodes) { n_nodes_ = n_nodes; }

void Matrix::set_n_edges(const int& n_edges) { n_edges_ = n_edges; }

std::istream& operator>>(std::istream& is, Matrix& matrix) {
  int n_nodes = 0, n_edges = 0;
  is >> n_nodes;
  std::vector<std::vector<double>> costs(n_nodes, std::vector<double>(n_nodes, -1.0));
  for (int i = 0; i < n_nodes; i++) { 
    costs[i][i] = 0;
    for (int j = i + 1; j < n_nodes; j++) {
      double cost;
      is >> cost;
      costs[i][j] = cost;
      costs[j][i] = cost;
      if (costs[i][j] != -1.0) n_edges++;
    }
  }
  matrix.set_matrix(costs);
  matrix.set_n_nodes(n_nodes);
  matrix.set_n_edges(n_edges);
  return is;
}

std::ostream& operator<<(std::ostream& os, const Matrix& matrix) {
  for (int i = 0; i < matrix.get_n_nodes(); i++) {
    os << i + 1 << ": ";
    for (int j = 0; j < matrix.get_n_nodes(); j++) {
      if (10.0 > matrix.get_matrix()[i][j] && matrix.get_matrix()[i][j] >= 0.0) os << " ";
      os << matrix.get_matrix()[i][j] << "  ";
    }
    os << "\n";
  }
  return os;
}
