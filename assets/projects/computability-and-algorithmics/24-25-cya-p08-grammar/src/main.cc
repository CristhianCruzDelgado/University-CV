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
 * x/x/202x - Code created 
 * General requirements for the program to work
 * Modified files: (main.cc, tools.h/.cc, MyException.h/.cc and Makefile)
 * 
 * ## v2 ##
 * x/x/202x - Lab development
 * Specific requirements
 * Modified files: (x.h/.cc)
 */

#include "tools.h"

int main(int argc, char* argv[]) {
  try {
    
  } catch (const MyException& exception) {
    std::cerr << exception.what();
  } catch (const std::exception& std_exception) {
    std::cerr << std_exception.what() << "\n";
  } catch (...) {
    std::cerr << "Other error\n";
  }
  return 0;
}