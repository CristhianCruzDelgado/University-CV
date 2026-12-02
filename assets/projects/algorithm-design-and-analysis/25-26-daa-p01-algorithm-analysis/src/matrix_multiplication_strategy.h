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

#ifndef MATRIX_MULTIPLICATION_STRATEGY_H_
#define MATRIX_MULTIPLICATION_STRATEGY_H_

#include <iostream>

#include "matrix.h"
#include "matrix_create.h"
#include "my_exception.h"

class MultiplicationStrategy {
 public:
  virtual ~MultiplicationStrategy() = default;
  virtual Matrix multiply(const Matrix&, const Matrix&) const = 0;
};

class MultiplicationStrategyRow : public MultiplicationStrategy {
 public:
  Matrix multiply(const Matrix&, const Matrix&) const override;
};

class MultiplicationStrategyCol : public MultiplicationStrategy {
 public:
  Matrix multiply(const Matrix&, const Matrix&) const override;
};

#endif
