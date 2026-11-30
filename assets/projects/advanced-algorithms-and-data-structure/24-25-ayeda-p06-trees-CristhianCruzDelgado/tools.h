/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 6: trees (ADT)
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 29/4/2025
 * File tools.h: client program helpers.
 */

#ifndef TOOLS_H_
#define TOOLS_H_

#include <fstream>

#include "AB.h"
#include "ABB.h"
#include "AVL.h"
#include "TreeException.h"
#include "nif.h"

enum Init { is_manual, is_random, is_file };

struct ProgramOptions {
  bool show_help = true;
  bool is_abb = false;
  bool is_avl = false;
  Init init = is_manual;
  unsigned size = 0;
  char* file = nullptr;
  bool show_trace = false;
};

unsigned show_help() {
  std::cout << "usage:\n  ./tree -ab <abb|avl> "
               "-init <manual|random|file> [s] [f] -trace <y|n>\n";
  return 0;
}

void show_menu() {
  std::cout << "\n[0] Exit\n"
               "[1] Insert key\n"
               "[2] Search key\n"
               "[3] Show tree\n\n";
}

ProgramOptions parse_args(int argc, char* argv[]) {
  if (argc < 2) throw TreeBadArgs();
  if (std::string(argv[1]) == "-help") return ProgramOptions();
  ProgramOptions args_values;
  args_values.show_help = false;
  unsigned it = 1;
  // 1st option
  if (it + 1 < argc && std::string(argv[it++]) == "-ab") {
    if (std::string(argv[it]) == "abb")
      args_values.is_abb = true;
    else if (std::string(argv[it]) == "avl")
      args_values.is_avl = true;
    else
      throw TreeBadArgs();
  } else {
    throw TreeBadArgs();
  }
  it++;
  // 2nd option
  if (it < argc && std::string(argv[it++]) == "-init") {
    if (it < argc && std::string(argv[it]) == "manual") {
      args_values.init = is_manual;
    } else if (it + 1 < argc && std::string(argv[it]) == "random") {
      args_values.init = is_random;
      args_values.size = std::strtoul(argv[++it], nullptr, 10);
    } else if (it + 2 < argc && std::string(argv[it]) == "file") {
      args_values.init = is_file;
      args_values.size = std::strtoul(argv[++it], nullptr, 10);
      args_values.file = argv[++it];
    } else {
      throw TreeBadArgs();
    }
  } else {
    throw TreeBadArgs();
  }
  it++;
  // 3rd option
  if (args_values.is_avl) {
    if (it + 1 < argc && std::string(argv[it++]) == "-trace") {
      if (std::string(argv[it]) == "y")
        args_values.show_trace = true;
      else if (std::string(argv[it]) == "n")
        args_values.show_trace = false;
      else
        throw TreeBadArgs();
    } else {
      throw TreeBadArgs();
    }
  }
  return args_values;
}

AB<nif>* create_tree(const ProgramOptions& program_options) {
  AB<nif>* tree = nullptr;
  unsigned size = program_options.size;
  bool show_trace = program_options.show_trace;
  switch (program_options.init) {
    case is_manual: {
      if (program_options.is_abb) tree = new ABB<nif>();
      if (program_options.is_avl) tree = new AVL<nif>(show_trace);
      break;
    }
    case is_random: {
      srand(time(nullptr));
      if (program_options.is_abb) tree = new ABB<nif>();
      if (program_options.is_avl) tree = new AVL<nif>(show_trace);
      for (unsigned u = 0; u < size; u++) {
        tree->insert(nif());
      }
      break;
    }
    case is_file: {
      std::ifstream input(program_options.file);
      if (!input.is_open()) {
        throw TreeBadArgs();
      }
      if (program_options.is_abb) tree = new ABB<nif>();
      if (program_options.is_avl) tree = new AVL<nif>(show_trace);
      std::cout << "Processing nodes of " << program_options.file << "...\n";
      input >> *tree;
      input.close();
      break;
    }
    default:
      throw TreeBadArgs();
  }
  return tree;
}

void insert_key(AB<nif>* tree) {
  std::cout << "\nInsert Key: ";
  nif key;
  std::cin >> key;
  if (tree->insert(key))
    std::cout << *tree << "\n";
  else
    std::cout << "is already in\n";
}

void search_key(AB<nif>* tree) {
  std::cout << "\nSearch Key: ";
  nif key;
  std::cin >> key;
  if (tree->search(key))
    std::cout << "was found\n";
  else
    std::cout << "was not found\n";
}

void show_tree(AB<nif>* tree) {
  std::cout << "\n";
  tree->inorder();
  std::cout << "\n";
}

unsigned menu_main(AB<nif>* tree) {
  show_menu();
  unsigned menu_option = 4;
  while (menu_option != 0) {
    std::cout << "Execute: ";
    std::cin >> menu_option;
    if (menu_option == 1) insert_key(tree);
    if (menu_option == 2) search_key(tree);
    if (menu_option == 3) show_tree(tree);
    std::cout << "\n";
  }
  std::cout << "Bye!\n";
  return 0;
}

#endif