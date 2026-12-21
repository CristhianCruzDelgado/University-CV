/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 4: hash search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 25/3/2025
 * File tools.h: header file.
 */

#ifndef TOOLS_H_
#define TOOLS_H_

#include <fstream>

#include "HashTable.h"
#include "ScatterSearchException.h"
#include "nif.h"

struct ProgramOptions {
  unsigned table_size;
  const char* dispersion_code;
  bool is_close;
  unsigned block_size;
  const char* exploration_code;
  unsigned keys_size;
  const char* output_file;
};

ProgramOptions parse_args(int argc, char* argv[]) {
  if (argc < 10) {
    throw ScatterSearchBadArgs();
  }
  ProgramOptions args_values{0, "", true, 0, "", 0, ""};
  if (std::string(argv[1]) == "-ts") {
    args_values.table_size = std::strtoul(argv[2], nullptr, 10);
  } else {
    throw ScatterSearchBadArgs();
  }
  if (std::string(argv[3]) == "-fd") {
    args_values.dispersion_code = argv[4];
  } else {
    throw ScatterSearchBadArgs();
  }
  if (std::string(argv[5]) == "-hash") {
    if (std::string(argv[6]) == "open") {
      args_values.is_close = false;
    } else if (std::string(argv[6]) == "close") {
      args_values.is_close = true;
    } else {
      throw ScatterSearchBadArgs();
    }
  } else {
    throw ScatterSearchBadArgs();
  }
  if (args_values.is_close) {
    if (argc < 14) {
      throw ScatterSearchBadArgs();
    }
    if (std::string(argv[7]) == "-bs") {
      args_values.block_size = std::strtoul(argv[8], nullptr, 10);
    } else {
      throw ScatterSearchBadArgs();
    }
    if (std::string(argv[9]) == "-fe") {
      args_values.exploration_code = argv[10];
    } else {
      throw ScatterSearchBadArgs();
    }
    if (std::string(argv[11]) == "-ks") {
      args_values.keys_size = std::strtoul(argv[12], nullptr, 10);
    } else {
      throw ScatterSearchBadArgs();
    }
    args_values.output_file = argv[13];
  } else {
    if (std::string(argv[7]) == "-ks") {
      args_values.keys_size = std::strtoul(argv[8], nullptr, 10);
    } else {
      throw ScatterSearchBadArgs();
    }
    args_values.output_file = argv[9];
  }
  return args_values;
}

Sequence<nif>* create_hash_table(const ProgramOptions& program_options) {
  unsigned ts = program_options.table_size, bs = program_options.block_size;
  const char *dc = program_options.dispersion_code,
             *ec = program_options.exploration_code;
  Sequence<nif>* hash_table = nullptr;
  DispersionFunction<nif>* df = DispersionFunction<nif>::create(ts, dc);
  if (program_options.is_close) {
    ExplorationFunction<nif>* ef = ExplorationFunction<nif>::create(*df, ec);
    hash_table = new HashTable<nif>(ts, *df, bs, *ef);
  } else {
    hash_table = new HashTable<nif, dynamicSequence<nif>>(ts, *df);
  }
  return hash_table;
}

void fill_hash_table(const std::vector<nif>& key_values,
                     Sequence<nif>* hash_table) {
  for (auto& key : key_values) {
    bool insertion = hash_table->insert(key);
    if (insertion) {
      std::cout << "inserted successfully\n";
    } else {
      std::cout << "something wrong..\n";
    }
  }
}

void write_file(const char* argv, Sequence<nif>* hash_table) {
  std::ofstream output(argv);
  if (!output.is_open()) {
    throw ScatterSearchBadArgs();
  }
  output << *hash_table;
  output.close();
}

#endif