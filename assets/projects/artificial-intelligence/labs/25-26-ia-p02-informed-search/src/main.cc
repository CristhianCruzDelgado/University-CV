/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Artificial Intelligence
 * Year: 3rd
 * Lab 2: informed search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 08/10/2025
 * File main.cc: client program.
 *    
 * Version history
 * 
 * ## v1 ##
 * 08/10/2025 - Code created 
 * General requirements for the program to work
 * Modified files: (main.cc, tools.h/.cc, matrix.h/.cc, position.h/.cc MyException.h/.cc and Makefile)
 * 
 * ## v2 ##
 * 11/10/2025 - Lab development I
 * Specific requirements
 * Modified files: (tools.h/.cc and node.h/.cc)
 * 
 * ## v3 ##
 * 13/10/2025 - Lab development II
 * Specific requirements
 * Modified files: (tools.h/.cc)
 */

#include "tools.h"

int main(int argc, char* argv[]) {
  try {
    ProgramOptions program_options = parse_args(argc, argv);
    Matrix maze = read_maze(program_options);
    static_search(program_options, maze);
  } catch (const MyException& exception) {
    std::cerr << exception.what();
  } catch (const std::exception& std_exception) {
    std::cerr << std_exception.what() << "\n";
  } catch (...) {
    std::cerr << "Other error\n";
  }
  return 0;
}