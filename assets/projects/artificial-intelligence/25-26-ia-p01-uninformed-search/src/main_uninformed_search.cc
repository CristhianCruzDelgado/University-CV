/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Artificial Intelligence
 * Year: 3rd
 * Lab 1: uninformed search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 24/09/2025
 * File main_uninformed_search.cc: client program.
 */

#include "tools.h"

int main(int argc, char* argv[]) {
  try 
  {
    ProgramOptions program_options = parse_args(argc, argv);
    Matrix cost_matrix = read_input(program_options);
    execute_search(program_options, cost_matrix);
    program_options.input.close();
    program_options.output.close();
  } 
  catch (const MyException& exception) 
  {
    std::cerr << exception.what();
  } 
  catch (...) 
  {
    std::cerr << "Other error\n";
  }
  return 0;
}