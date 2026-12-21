/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Algorithm Design and Analysis
 * Curso: 3º
 * Practice 01: Algorithm analysis
 * Autor: Cristhian Adoney Cruz Delgado
 * Correo: alu0101648293@ull.edu.es
 * Fecha: 03/02/2026
 */

#ifndef MATRIX_H_
#define MATRIX_H_

#include <iostream>
#include <vector>

#include "my_exception.h"

class Create;

class MultiplicationStrategy;

class Matrix {
 public:
  // Constructor
  Matrix();

  // Generate
  void generate(int, int);

  // Getters
  const int& get_num_row() const;
  const int& get_num_col() const;

  // Setters
  void set_num_row(const int&);
  void set_num_col(const int&);
  void set_matrix(const std::vector<std::vector<double>>&);
  void set_generator(Create*);
  void set_strategy(MultiplicationStrategy*);

  // Access operator
  double& operator()(int i, int j);
  const double& operator()(int i, int j) const;

  // Multiply
  Matrix multiply(const Matrix&) const;

 private:
  int num_row_;
  int num_col_;
  std::vector<std::vector<double>> matrix_;
  Create* generator_;
  MultiplicationStrategy* strategy_;
};

// Output stream operator
std::ostream& operator<<(std::ostream&, const Matrix&);

#endif
