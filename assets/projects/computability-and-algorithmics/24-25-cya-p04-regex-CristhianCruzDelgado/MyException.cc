/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 4: regex
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 29/09/2024
 * File MyException.cc: exception handling file.
 */

#include "MyException.h"

MyException::MyException(std::string_view exception) : exception_(exception) {}

const char* MyException::what() const noexcept { return exception_.c_str(); }

BadArgs::BadArgs() : MyException("error: BadArgs\ntry: ./p04_code_analyzer --help\n") {}

ShowHelp::ShowHelp() : MyException("help: The program analyze C++ code\n"
                                   "try: ./p04_code_analyzer code.cc codescheme.txt\n") {}