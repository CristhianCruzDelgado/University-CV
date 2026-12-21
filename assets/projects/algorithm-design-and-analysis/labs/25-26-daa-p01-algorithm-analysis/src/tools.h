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

#ifndef TOOLS_H_
#define TOOLS_H_

#include <chrono>
#include <iostream>
#include <string>

#include "matrix.h"
#include "matrix_create.h"
#include "matrix_multiplication_strategy.h"
#include "my_exception.h"

struct ProgramOptions {
  int num_row_matrix_1;
  int num_col_matrix_1;
  int num_row_matrix_2;
  int num_col_matrix_2;
  int num_analysis_it;
};

void validate_arg(const int&, const char*);

void validate_int(const int&);

void validate(const ProgramOptions&);

long long int analysis_multiply(const Matrix&, const Matrix&, const int&);

#endif
