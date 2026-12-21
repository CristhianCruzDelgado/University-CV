/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 2: strings
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 19/09/2024
 * File MyException.h: exception handling file.
 */

#include "MyException.h"

MyException::MyException(std::string_view exception) : exception_(exception) {}

const char* MyException::what() const noexcept { return exception_.c_str(); }

BadArgs::BadArgs() : MyException("error: BadArgs\ntry: ./p02_strings --help\n") {}

ShowHelp::ShowHelp() : MyException("help: The program has coded the following "
                                   "operations on strings and languages.\n" 
                                   "1. Show alphabet: 'alphabet'\n"
                                   "2. Show string length: 'length'\n"
                                   "3. Show string reverse: 'reverse'\n"
                                   "4. Show language compose of prefixes: 'prefixes'\n"
                                   "5. ... of sufixes: 'sufixes'\n"
                                   "try: ./p02_strings data/filein.txt data/fileout.txt Opcode\n") {}

BadInput::BadInput() : MyException("error: BadInput\ntry: Check the input format. "
                                   "A symbol can not be '&'\n") {}