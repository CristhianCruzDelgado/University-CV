#include "tools.h"

std::expected<Program_options, Args_errors> ParseArgs(int argc, char* argv[]) {
  std::vector<std::string> args(argv + 1, argv + argc);
  if (argc < 2) {
    return std::unexpected(Args_errors::less_args);
  }
  if (argc > 4) {
    return std::unexpected(Args_errors::more_args);
  }
  Program_options options = {false, false, false, ""};
  int documents = 0;
  for (auto it = args.begin(); it != args.end(); it++) {
    if (*it == "-h" || *it == "--help") {
      options.show_help = true;
    } else if (*it == "-v" || *it == "--verbose") {
      options.show_details = true;
    } else if (*it == "-x") {
      options.check_docsize = true;
    } else if (!it->starts_with("-")) {
      options.document_name = std::string(*it);
      documents++;
    } else {
      return std::unexpected(Args_errors::unknown_options);
    }
  }
  if (documents > 1) {
    return std::unexpected(Args_errors::unknown_document);
  }
  if (options.document_name.empty() && !options.show_help) {
    return std::unexpected(Args_errors::no_document);
  }
  return options;
}
