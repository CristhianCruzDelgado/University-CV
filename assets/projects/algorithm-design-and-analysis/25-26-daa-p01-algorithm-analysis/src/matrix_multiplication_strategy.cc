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

#include "matrix_multiplication_strategy.h"

Matrix MultiplicationStrategyRow::multiply(const Matrix& A, const Matrix& B) const {
  int m1 = A.get_num_row(), n1 = A.get_num_col(), 
      m2 = B.get_num_row(), n2 = B.get_num_col();

  if (n1 != m2) throw BadSize();

  Create *empty = new CreateEmpty;
  Matrix C; 
  C.set_generator(empty);
  C.generate(m1, n2);
  delete empty;

  for (int i = 0; i < m1; ++i)
    for (int j = 0; j < n2; ++j)
      for (int k = 0; k < n1; ++k)
        C(i,j) += A(i, k) * B(k, j);

  return C;
}

Matrix MultiplicationStrategyCol::multiply(const Matrix& A, const Matrix& B) const {
  int m1 = A.get_num_row(), n1 = A.get_num_col(), 
      m2 = B.get_num_row(), n2 = B.get_num_col();

  if (n1 != m2) throw BadSize();

  Create *empty = new CreateEmpty;
  Matrix C; 
  C.set_generator(empty);
  C.generate(m1, n2);
  delete empty;

  for (int i = 0; i < m1; ++i)
    for (int j = 0; j < n2; ++j)
      for (int k = 0; k < m2; ++k)
        C(j, i) += A(i, k) * B(k, j);

  return C;
}
