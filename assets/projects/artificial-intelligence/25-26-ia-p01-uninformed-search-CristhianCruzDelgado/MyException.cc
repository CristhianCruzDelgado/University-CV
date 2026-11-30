/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Artificial Intelligence
 * Year: 3rd
 * Lab 1: uninformed search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 24/09/2025
 * File MyException.cc: exception handling file.
 */   

#include "MyException.h"

MyException::MyException(std::string_view exception) : exception_(exception) {}

const char* MyException::what() const noexcept { return exception_.c_str(); }

BadArgs::BadArgs() : MyException("error: BadArgs\ntry: ./uninformed_search --help\n") {}

ShowHelp::ShowHelp() : MyException("help: The program has coded the following uninformed searchs.\n" 
                                   "1. Breadth-First-Search: 'BFS'\n"
                                   "2. Depth-First-Search: 'DFS'\n"
                                   "Matrix range: (1 - 100, 1 - 100). Then, enter start and goal node.\n"
                                   "try: ./uninformed_search BFS|DFS start goal graphXX.txt table.txt\n") {}