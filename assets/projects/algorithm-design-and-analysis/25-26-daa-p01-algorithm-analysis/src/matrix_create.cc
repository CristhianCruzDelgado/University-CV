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

#include "matrix_create.h"

Matrix CreateDefault::create(int m, int n) const {
  if (m < 0 || n < 0) throw BadRange();

  Matrix matrix;
  matrix.set_num_row(m), matrix.set_num_col(n);
  matrix.set_matrix(std::vector<std::vector<double>>());
      
  return matrix;
}

Matrix CreateEmpty::create(int m, int n) const {
  if (m < 0 || n < 0) throw BadRange();

  Matrix matrix;
  matrix.set_num_row(m), matrix.set_num_col(n);
  matrix.set_matrix(std::vector<std::vector<double>>(m, std::vector<double>(n, 0.0)));
      
  return matrix;
}

Matrix CreateRandom::create(int m, int n) const {
  if (m < 0 || n < 0) throw BadRange();

  Matrix matrix;
  matrix.set_num_row(m), matrix.set_num_col(n);
  matrix.set_matrix(std::vector<std::vector<double>>(m, std::vector<double>(n)));

  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_real_distribution<double> dist(-10.0, 10.0);
  
  for (int i = 0; i < m; i++) 
    for (int j = 0; j < n; j++)
      matrix(i, j) = std::trunc(dist(gen) * 100.00) / 100.00;

  return matrix;
}
