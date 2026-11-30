/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Artificial Intelligence
 * Year: 3rd
 * Lab 2: informed search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 08/10/2025
 * File matrix.h: declaration file.
 */

#ifndef matrix_H_
#define matrix_H_

#include "position.h"
#include "MyException.h"

#include <cmath>
#include <iostream>
#include <random>
#include <vector>

class Matrix {
 public:
  // Default onstructor
  Matrix();
  // Assignation operator
  Matrix& operator=(Matrix&);
  // Destructor
  ~Matrix();
  // Getters
  const std::vector<std::vector<char>>& get_matrix() const;
  const int& get_n_row() const;
  const int& get_n_col() const;
  const Position& get_entry() const;
  const Position& get_exit() const;
  const double& get_one_proportion() const;
  // Setters
  void set_matrix(const std::vector<std::vector<char>>&);
  void set_n_row(const int&);
  void set_n_col(const int&);
  void set_entry(const Position&);
  void set_exit(const Position&);
  void set_one_proportion(const double& other);
  // Access operator
  char& operator()(int i, int j);
  const char& operator()(int i, int j) const;

  // Especific for p02
  void initial_changes();
  int manhattan_heuristic(const Position&);
  int heuclidian_heuristic(const Position&);
  void clean(const char&);
  void update(const double&, const double&, const int&);
  double calculate_one_proportion();

 private:
  int n_row_;
  int n_col_; 
  std::vector<std::vector<char>> matrix_;
  Position entry_;
  Position exit_;
  double one_proportion_;
};

// input & output stream operator
std::istream& operator>>(std::istream&, Matrix&);
std::ostream& operator<<(std::ostream&, const Matrix&);

#endif