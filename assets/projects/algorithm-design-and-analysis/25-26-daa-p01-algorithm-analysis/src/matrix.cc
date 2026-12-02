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

#include "matrix.h"
#include "matrix_create.h"
#include "matrix_multiplication_strategy.h"

// Constructor
Matrix::Matrix() : generator_(nullptr), strategy_(nullptr) {}

// Generate
void Matrix::generate(int m, int n) { *this = generator_->create(m, n); }

// Getters
const int& Matrix::get_num_row() const { return num_row_; }
const int& Matrix::get_num_col() const { return num_col_; }

// Setters
void Matrix::set_num_row(const int& num_row) { num_row_ = num_row; }
void Matrix::set_num_col(const int& num_col) { num_col_ = num_col; }
void Matrix::set_matrix(const std::vector<std::vector<double>>& matrix) { matrix_ = matrix; }
void Matrix::set_generator(Create* generator) { generator_ = generator; }
void Matrix::set_strategy(MultiplicationStrategy* strategy) { strategy_ =  strategy; }

// Access operator
double& Matrix::operator()(int i, int j) { 
  if (i < 0 || i >= num_row_ || j < 0 || j >= num_col_) throw BadIndex();
  return matrix_[i][j]; 
}

const double& Matrix::operator()(int i, int j) const { 
  if (i < 0 || i >= num_row_ || j < 0 || j >= num_col_) throw BadIndex();
  return matrix_[i][j]; 
}

// Multiply
Matrix Matrix::multiply(const Matrix& B) const { return strategy_->multiply(*this, B); }

// Output stram operator
std::ostream& operator<<(std::ostream& os, const Matrix& matrix) {
  for (int i = 0; i < matrix.get_num_row(); i++) {
    for (int j = 0; j < matrix.get_num_col(); j++) {
      os << matrix(i, j) << " ";
    }
    os << "\n";
  }
  return os;
}
