/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 4: regex
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 29/09/2024
 * File tools.h: client program declaration file.
 */

#ifndef TOOLS_H_
#define TOOLS_H_

#include "scheme.h"
#include "MyException.h"

#include <fstream>
#include <iostream>
#include <string>
#include <utility>

std::pair<std::string, std::string> parse_args(int argc, char* argv[]);

void analyzer(std::pair<std::string, std::string>&);

#endif