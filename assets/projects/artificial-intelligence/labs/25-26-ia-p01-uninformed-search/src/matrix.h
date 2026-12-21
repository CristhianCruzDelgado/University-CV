/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Artificial Intelligence
 * Year: 3rd
 * Lab 1: uninformed search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 26/09/2025
 * File matrix.h: declaration file.
 */

#ifndef MATRIX_H_
#define MATRIX_H_

#include <iostream>
#include <vector>

class Matrix {
 public:
  // Constructor 
  Matrix();
  // Destructor
  ~Matrix();
  // getter
  const std::vector<std::vector<double>>& get_matrix() const;
  const int& get_n_nodes() const;
  const int& get_n_edges() const;
  // setter
  void set_matrix(const std::vector<std::vector<double>>&);
  void set_n_nodes(const int&);
  void set_n_edges(const int&);

 private:
  std::vector<std::vector<double>> matrix_;
  int n_nodes_;
  int n_edges_;
};

// input/ouput stream operator
std::istream& operator>>(std::istream&, Matrix&);
std::ostream& operator<<(std::ostream&, const Matrix&);

#endif