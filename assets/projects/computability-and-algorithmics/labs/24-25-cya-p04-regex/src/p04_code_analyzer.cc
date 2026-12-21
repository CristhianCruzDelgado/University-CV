/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 4: regex
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 29/09/2024
 * File p04_code_analyzer.cc: client program.
 *    
 * Version history
 * ## v1 ##
 * 29/09/2024 - Code created 
 * General requirements for the program to work
 * Modified files: (p04_analyzer.cc, tools.h/.cc, MyException.h/.cc and Makefile)
 * ## v2 ##
 * 02/10/2024 - Lab development
 * Specific requirements. Object-oriented programming
 * Modified files: (scheme.h/.cc)
 */

#include "tools.h"

int main(int argc, char* argv[]) {
  try {
    std::pair<std::string, std::string> files = parse_args(argc, argv);
    analyzer(files);
  } catch (const MyException& exception) {
    std::cerr << exception.what();
  } catch (const std::exception& std_exception) {
    std::cerr << std_exception.what() << "\n";
  } catch (...) {
    std::cerr << "Other error\n";
  }
  return 0;
}