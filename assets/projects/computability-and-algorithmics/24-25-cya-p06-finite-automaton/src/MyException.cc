/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 6: finite automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 16/10/2024
 * File MyException.h: exception handling file.
 */

#include "MyException.h"

MyException::MyException(std::string_view exception) : exception_(exception) {}

const char* MyException::what() const noexcept { return exception_.c_str(); }

BadArgs::BadArgs() : MyException("error: BadArgs\ntry: ./p06_finite_automaton_simulator --help\n") {}

ShowHelp::ShowHelp() : MyException("help:The program simulate a finite automaton\n"
                                   "input.fa include the finite automaton\n"
                                   "input.txt include the strings to test\n"
                                   "try: ./p06_finite_automaton_simulator data/input1.fa data/input.txt\n") {}

BadSymbolInput::BadSymbolInput() : MyException("error: BadSymbolInput\ntry: Check the input format. "
                                               "A symbol can not be '&' or ' '\n") {}

BadFiniteAutomatonInput::BadFiniteAutomatonInput() : MyException("error: BadFiniteAutomatonInput\ntry: Check the input format. "
                                                                 "  Line 1: alphabet symbols.\n"
                                                                 "  Line 2: number of states.\n"
                                                                 "  Line 3: start state.\n"
                                                                 "  Line-by-line content of the following lines:\n"
                                                                 "    - state number (0, 1, 2, ...).\n"
                                                                 "    - final state (yes: 1; no: 0).\n"
                                                                 "    - number of transitions.\n"
                                                                 "    - For each transition:\n"
                                                                 "      + required input symbol"
                                                                 "      + next state.\n") {}