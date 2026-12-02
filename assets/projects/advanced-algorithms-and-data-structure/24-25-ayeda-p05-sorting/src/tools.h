/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 5: sorting
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 8/4/2025
 * File tools.h: header file.
 */

#ifndef TOOLS_H_
#define TOOLS_H_

#include <fstream>

#include "Sequence.h"
#include "SortException.h"
#include "SortMethod.h"
#include "nif.h"

struct ProgramOptions {
  bool show_help;
  unsigned sequence_size;
  const char* sort_code;
  bool is_manual_init;
  bool is_random_init;
  bool is_file_init;
  const char* input_file;
  bool show_trace;
};

void show_help() {
  std::cout << "usage:\n  ./sort -size <> -ord <> -init <> [] -trace <>\n"
               "  -size <sequence size>\n"
               "  -ord <sort code>\n"
               "  -init <manual|random|input> [input file]\n"
               "  -trace <y|n>\n";
}

ProgramOptions parse_args(int argc, char* argv[]) {
  ProgramOptions args_values{false, 0, "", false, false, false, ""};
  if (argc > 1 && std::string(argv[1]) == "-help") {
    args_values.show_help = true;
    return args_values;
  }
  if (argc < 9) {
    throw SortBadArgs();
  }
  if (std::string(argv[1]) == "-size") {
    args_values.sequence_size = std::strtoul(argv[2], nullptr, 10);
  } else {
    throw SortBadArgs();
  }
  if (std::string(argv[3]) == "-ord") {
    args_values.sort_code = argv[4];
  } else {
    throw SortBadArgs();
  }
  if (std::string(argv[5]) == "-init") {
    if (std::string(argv[6]) == "manual") {
      args_values.is_manual_init = true;
    } else if (std::string(argv[6]) == "random") {
      args_values.is_random_init = true;
    } else if (std::string(argv[6]) == "file") {
      args_values.is_file_init = true;
      if (argc < 10) {
        throw SortBadArgs();
      }
      args_values.input_file = argv[7];
    } else {
      throw SortBadArgs();
    }
  } else {
    throw SortBadArgs();
  }
  unsigned index = args_values.is_file_init ? 8 : 7;
  if (std::string(argv[index]) == "-trace") {
    index++;
    if (std::string(argv[index]) == "n") {
      args_values.show_trace = false;
    } else if (std::string(argv[index]) == "y") {
      args_values.show_trace = true;
    } else {
      throw SortBadArgs();
    }
  } else {
    throw SortBadArgs();
  }
  return args_values;
}

staticSequence<nif> sequence_manual_creation(unsigned size) {
  std::cout << "Enter " << size << " NIFs\n";
  staticSequence<nif> sequence(size);
  std::cin >> sequence;
  return sequence;
}

staticSequence<nif> sequence_random_creation(unsigned size) {
  srand(time(nullptr));
  std::vector<nif> vector(size);
  staticSequence<nif> sequence(vector, vector.size());
  return sequence;
}

staticSequence<nif> sequence_read_creation(unsigned size, const char* file) {
  std::ifstream input(file);
  if (!input.is_open()) {
    throw SortBadInput();
  }
  staticSequence<nif> sequence(size);
  input >> sequence;
  input.close();
  return sequence;
}

staticSequence<nif> create_sequence(const ProgramOptions& program_options) {
  if (program_options.is_manual_init) {
    return sequence_manual_creation(program_options.sequence_size);
  } else if (program_options.is_random_init) {
    return sequence_random_creation(program_options.sequence_size);
  } else {
    return sequence_read_creation(program_options.sequence_size,
                                  program_options.input_file);
  }
}

void sort_sequence(staticSequence<nif>& sequence,
                   const ProgramOptions& program_options) {
  SortMethod<nif>* sort_method =
      SortMethod<nif>::create(sequence, program_options.sort_code);
  std::cout << "Trace: " << sequence << "\n\nSorting...\n";
  sort_method->sort(program_options.show_trace);
  std::cout << "\nSorted: " << sort_method->get_sequence() << "\n";
  delete sort_method;
}

#endif