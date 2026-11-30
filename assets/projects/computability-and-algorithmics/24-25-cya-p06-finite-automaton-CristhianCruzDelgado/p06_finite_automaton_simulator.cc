/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 6: finite automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 16/10/2024
 * File p02_strings.cc: client program.
 *    
 * Version history
 * ## v1 ##
 * 16/10/2024 - Code created 
 * General requirements for the program to work
 * Modified files: (p06_finite_automaton_simulator.cc, tools.h/.cc, MyException.h/.cc, Makefile + p02_strings(symbol.h/.cc, alphabet.h/.cc, string.h/.cc and alphabet.h/.cc)
 * ## v2 ##
 * 17/10/2024 - Lab development
 * Specific requirements. Object-oriented programming
 * Modified files: (finite_automaton.h/.cc)
 * ## v3 ##
 * 18/10/2024 - Lab development
 * Specific requirements. Methods of the finite automaton
 * Modified files: (finite_automaton.h/.cc)
 */

#include "tools.h"

int main (int argc, char* argv[]) {
  try {
    ProgramOptions program_options = parse_args(argc, argv);
    finite_automaton_simulator(program_options);
  } catch (const MyException& exception) {
    std::cerr << exception.what();
  } catch (const std::exception& std_exception) {
    std::cerr << std_exception.what() << "\n";
  } catch (...) {
    std::cerr << "Other error\n";
  }
  return 0;
}