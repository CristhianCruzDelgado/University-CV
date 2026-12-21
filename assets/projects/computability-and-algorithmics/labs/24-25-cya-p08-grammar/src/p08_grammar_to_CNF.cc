/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 8: grammar to CNF
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 30/10/2024
 * File p08_grammar_to_CNF.cc: client program.
 *    
 * Version history
 * 
 * ## v1 ##
 * 30/10/2024 - Code created 
 * General requirements for the program to work
 * Modified files: (main.cc, tools.h/.cc, MyException.h/.cc and Makefile + p02_strings/ (symbol.h/.cc, alphabet.h/.cc and string.h/.cc)
 * 
 * ## v2 ##
 * 1/11/2024 - Lab development
 * Specific requirements (reading and writing grammars)
 * Modified files: (grammar.h/.cc)
 * 
 * ## v3 ##
 * 2/11/2024 - Lab development
 * Specific requirements (grammars in Chomsky Normal Form)
 * Modified files: (grammar.h/.cc)
 */

#include "tools.h"

int main(int argc, char* argv[]) {
  try {
    ProgramOptions program_options = parse_args(argc, argv);
    Grammar grammar;
    program_options.input_gra >> grammar;
    program_options.input_gra.close();
    std::cout << grammar;
    program_options.output_gra << grammar.CNF();
    program_options.output_gra.close();

  } catch (const MyException& exception) {
    std::cerr << exception.what();
  } catch (const std::exception& std_exception) {
    std::cerr << std_exception.what() << "\n";
  } catch (...) {
    std::cerr << "Other error\n";
  }
  return 0;
}