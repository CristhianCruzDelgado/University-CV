/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 4: hash search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 25/3/2025
 * File scatter_search_main.cc: client program.
 *
 * Good trace: ./scatter_search -ts 10 -fd Module -hash close
 * -bs 16 -fe Lineal -ks 150 output.txt
 */

#include "tools.h"

int main(int argc, char* argv[]) {
  srand(time(nullptr));  // to generate key_values
  try {
    ProgramOptions program_options = parse_args(argc, argv);
    std::vector<nif> key_values(program_options.keys_size);
    Sequence<nif>* hash_table = create_hash_table(program_options);
    fill_hash_table(key_values, hash_table);
    write_file(program_options.output_file, hash_table);
  } catch (const ScatterSearchException& exception) {
    std::cerr << exception.what();
  } catch (const std::exception& exception) {
    std::cerr << "error: " << exception.what() << "\n";
  } catch (...) {
    std::cerr << "error: other\n";
  }
  return 0;
}