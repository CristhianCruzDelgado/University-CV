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

#include "tools.h"

void validate_arg(const int& argc, const char* is_help) {
  if (argc == 2) if (std::string(is_help) == "--help") throw ShowHelp();
  if (argc != 6) throw BadArgs();
}

void validate_int(const int& value) {
  if (value < 0) throw BadArgs();
  if (value > 9999) throw BadArgs();
}

void validate(const ProgramOptions& program_options) {
  validate_int(program_options.num_row_matrix_1);
  validate_int(program_options.num_col_matrix_1);
  validate_int(program_options.num_row_matrix_2);
  validate_int(program_options.num_col_matrix_2);
  validate_int(program_options.num_analysis_it);
}

long long int analysis_multiply(const Matrix& matrix_1, const Matrix& matrix_2, const int& n) {
  std::chrono::high_resolution_clock::time_point beg = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < n; i++) matrix_1.multiply(matrix_2);
  std::chrono::high_resolution_clock::time_point end = std::chrono::high_resolution_clock::now();
  std::chrono::nanoseconds ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end - beg);
  return ns.count();
}
