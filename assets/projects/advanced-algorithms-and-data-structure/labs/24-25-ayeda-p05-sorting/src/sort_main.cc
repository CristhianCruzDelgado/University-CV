/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 5: sorting
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 8/4/2025
 * File sort_main.cc: client program.
 */

#include "tools.h"

int main(int argc, char* argv[]) {
  try {
    auto program_options = parse_args(argc, argv);
    if (program_options.show_help) {
      show_help();
      return 0;
    }
    auto sequence = create_sequence(program_options);
    sort_sequence(sequence, program_options);
  } catch (const SortException& exception) {
    std::cerr << exception.what();
  } catch (...) {
    std::cerr << "error: other\n";
  }
  return 0;
}