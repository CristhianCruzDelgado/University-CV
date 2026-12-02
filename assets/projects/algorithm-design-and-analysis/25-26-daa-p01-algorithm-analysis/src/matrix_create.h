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

#ifndef MATRIX_CREATE_H_
#define MATRIX_CREATE_H_

#include <cmath>
#include <random>
#include <vector>

#include "matrix.h"

class Create {
 public:
  virtual ~Create() = default;
  virtual Matrix create(int, int) const = 0;
};

class CreateDefault : public Create {
 public:
  Matrix create(int, int) const override;
};

class CreateEmpty : public Create {
 public:
  Matrix create(int, int) const override;
};

class CreateRandom : public Create {
 public:
  Matrix create(int, int) const override;
};

#endif
