/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Operating Systems 2024-2025
 * Year: 2nd
 * Project: Application Program
 * File tools.h: header file.
 *
 * @author Cristhian Adoney Cruz Delgado alu0101648293@ull.edu.es
 * @date 27/11/2024
 * @brief This file contains the definitions for handling parameters
 */

#ifndef TOOLS_H_
#define TOOLS_H_

#include <expected>
#include <string>
#include <vector>

enum class Args_errors {
  less_args,
  more_args,
  unknown_document,
  no_document,
  unknown_options
};

struct Program_options {
  bool show_help;
  bool show_details;
  bool check_docsize;
  std::string document_name;
};

std::expected<Program_options, Args_errors> ParseArgs(int, char* argv[]);

#endif