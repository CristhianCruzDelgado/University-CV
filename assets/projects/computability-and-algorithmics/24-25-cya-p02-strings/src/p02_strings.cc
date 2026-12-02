/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 2: strings
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 19/09/2024
 * File p02_strings.cc: client program.
 *    
 * Version history
 * ## v1 ##
 * 19/09/2024 - Code created 
 * General requirements for the program to work
 * Modified files: (p02_strings.cc, tools.h/.cc, MyException.h/.cc and Makefile)
 * ## v2 ##
 * 20-21/09/2024 - Lab development
 * Specific requirements. Object-oriented programming
 * Modified files: (symbol.h/.cc, alphabet.h/.cc, string.h/.cc and alphabet.h/.cc)
 * ## v3 ##
 * 22/09/2024 - Lab development
 * Specific requirements. Encode different opcodes
 * Modified files: (p02_strings.cc, tools.h/.cc and string.h/.cc)
 */

#include "tools.h"

int main(int argc, char* argv[]) {
  try {
    ProgramOptions program_options = parse_args(argc, argv);
    strings_operator(program_options);
    program_options.filein.close();
    program_options.fileout.close();
  } catch (const MyException& exception) {
    std::cerr << exception.what();
  } catch (...) {
    std::cerr << "Other error\n";
  }
  return 0;
}