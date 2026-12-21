/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Artificial Intelligence
 * Year: 3rd
 * Lab 2: informed search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 08/10/2025
 * File MyException.cc: exception handling file.
 */

#include "MyException.h"

MyException::MyException(std::string_view exception) : exception_(exception) {}

const char* MyException::what() const noexcept { return exception_.c_str(); }

BadArgs::BadArgs() : MyException("error: BadArgs\ntry: ./informed_search --help\n") {}

ShowHelp::ShowHelp() : MyException("help: \n"
                                   "try: ./informed_search maze-X.txt output.txt zero_probability one_probability one_proportion retries\n"
                                   "zero probability: [0.0-1.0]\n"
                                   "one probability: [0.0-1.0]\n"
                                   "one proportion: [0-100]\n"
                                   "number of unsuccessful retries: [0-100]\n") {}