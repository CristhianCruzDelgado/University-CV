/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 6: trees (ADT)
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 29/4/2025
 * File tree_main.cc: client program.
 */

#include "tools.h"

// pointers by reference

int main(int argc, char* argv[]) {
  try {
    auto program_options = parse_args(argc, argv);
    if (program_options.show_help) return show_help();
    AB<nif>* tree = create_tree(program_options);
    return menu_main(tree);
  } catch (const TreeException& exception) {
    std::cerr << exception.what();
  } catch (...) {
    std::cerr << "error: other\n";
  }
  return 0;
}