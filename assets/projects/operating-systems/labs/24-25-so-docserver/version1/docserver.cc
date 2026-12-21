/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Operating Systems 2024-2025
 * Year: 2nd
 * Project: Application Program
 * File docserver.cc: client program.
 *
 * @author Cristhian Adoney Cruz Delgado alu0101648293@ull.edu.es
 * @date 27/11/2024
 * @brief This program shares documents over the Internet
 */

#include <cstring>
#include <iostream>

#include "manipulator.h"
#include "safe_map.h"
#include "tools.h"

int main(int argc, char* argv[]) {
  // ParseArgs()
  auto options = ParseArgs(argc, argv);
  if (!options.has_value()) {
    switch (options.error()) {
      case Args_errors::less_args:
        std::cerr << "The number of args it is not valid.\n"
                     "Minimum: ./ docserver ARCHIVE\n";
        break;
      case Args_errors::more_args:
        std::cerr << "The number of args it is not valid.\n"
                     "Maximum : 4\n";
        break;
      case Args_errors::unknown_document:
        std::cerr << "Include exactly one document.\n";
        break;
      case Args_errors::no_document:
        std::cerr << "No document include.\n";
        break;
      case Args_errors::unknown_options:
        std::cerr << "One or more options are invalid.\n";
        break;
      default:
        std::cerr << "Other error...\n";
        break;
    }
    return EXIT_FAILURE;
  }
  if (options.value().show_help) {
    std::cout << "docserver [-v | --verbose] [-h | --help] ARCHIVE\n"
              << "NO options: The program will show archive content.\n"
              << "-h or --help: Displays a help message about how to use the "
                 "program.\n"
              << "-v or --verbose: Displays informational messages about the "
                 "error.\n";
    return EXIT_SUCCESS;
  }

  // OpenFile()
  // ReadFile()
  // ShowResponse()
  auto mapped_document =
      MappedFile(options.value().document_name, options.value().show_details, options.value().check_docsize);
  if (!mapped_document.has_value()) {
    auto error = mapped_document.error();
    switch (error) {
      case EACCES:
        std::cout << "403 Forbidden\n\n";
        std::cerr << "Error (" << error
                  << ") in MappedFile(): " << std::strerror(error) << "\n";
        break;
      case ENOENT:
        std::cout << "404 Not Found\n\n";
        std::cerr << "Error (" << error
                  << ") in MappedFile(): " << std::strerror(error) << "\n";
        break;
      default:
        std::cout << "Not known error\n\n";
        std::cerr << "Error (" << error
                  << ") in MappedFile(): " << std::strerror(error) << "\n";
        break;
    }
    return EXIT_FAILURE;
  }
  SafeMap body = std::move(mapped_document.value());
  std::cout << "Content-Size: " << body.get_size() << "\n\n";
  std::cout << body.get_sv() << "\n";

  return EXIT_SUCCESS;
}