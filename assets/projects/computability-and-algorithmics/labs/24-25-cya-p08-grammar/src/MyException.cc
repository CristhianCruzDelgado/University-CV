/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 8: grammar to CNF
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 30/10/2024
 * File MyException.cc: exception handling file.
 */

#include "MyException.h"

MyException::MyException(std::string_view exception) : exception_(exception) {}

const char* MyException::what() const noexcept { return exception_.c_str(); }

BadArgs::BadArgs() : MyException("error: BadArgs\ntry: ./p08_grammar_to_CNF --help\n") {}

ShowHelp::ShowHelp() : MyException("help: The program convert a grammar to Chomsky Normal Form\n"
                                   "try: ./p08_grammar_to_CNF data/input.gra data/output.gra\n") {}

BadSymbolInput::BadSymbolInput() : MyException("error: BadSymbolInput\ntry: Check the input format. "
                                               "A symbol can not be '&' or ' '\n") {}

BadGrammarInput::BadGrammarInput() : MyException("error: BadGrammarInput\ntry: Check the input format.\n"
                                                 "  Line 1: number o alphabet symbols\n"
                                                 "  n line-by-line: alphabet symbol.\n"
                                                 "  Line n + 1: number of no terminals\n"
                                                 "  m line-by-line: no terminal.\n"
                                                 "  Line n + m + 2: number of productions.\n"
                                                 "  Line-by-line: left rigth\n"
                                                 "     left: no terminal\n"
                                                 "     rigth: termianls and no terminals\n") {}