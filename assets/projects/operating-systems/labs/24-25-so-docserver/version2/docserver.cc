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
#include <format>
#include <iostream>
#include <string_view>

#include "safe_map.h"
#include "tools.h"

int main(int argc, char* argv[]) {
  // ParseArgs()
  auto options = ParseArgs(argc, argv);
  if (!options.has_value()) {
    switch (options.error()) {
      case Args_errors::less_args:
        std::cerr << "Error (0) in ParseArgs(): The number of args it is not "
                     "valid.\nMinimum: ./ docserver ARCHIVE\n";
        break;
      case Args_errors::more_args:
        std::cerr << "Error (1) in ParseArgs(): The number of args it is not "
                     "valid.\nMaximum : 6\n";
        break;
      case Args_errors::missing_args:
        std::cerr << "Error (2) in ParseArgs(): No argument provide for one or "
                     "more options.\n";
        break;
      case Args_errors::unknown_document:
        std::cerr
            << "Error (3) in ParseArgs(): Include exactly one document.\n";
        break;
      case Args_errors::unknown_options:
        std::cerr
            << "Error (4) in ParseArgs(): One or more options are invalid.\n";
        break;
      default:
        std::cerr << "Error (?) in ParseArgs(): Other error...\n";
        break;
    }
    return EXIT_FAILURE;
  }
  if (options.value().show_help) {
    std::cout << "docserver [-v | --verbose] [-h | --help] [-p <port> | "
                 "--port <port>] ARCHIVE\n"
                 "NO options: The program listen on a "
                 "TCP port using sockets.\n"
                 "-h or --help: Displays a help message with usage.\n"
                 "-v or --verbose: Displays information about the "
                 "system library functions used.\n"
                 "-p or --port: Specifies the TCP port for the program to "
                 "listen incoming for connections.\n";
    return EXIT_SUCCESS;
  }

  // CreateSocket()
  // AssociateSocket()
  auto local_socket = MakeSocket(options.value().port_name);
  if (!local_socket.has_value()) {
    std::cerr << "Error (" << local_socket.error()
              << ") in MakeSocket(): " << std::strerror(local_socket.error())
              << "\n";
    return EXIT_FAILURE;
  }
  // ListeningSocket()
  int listen_result = ListeningSocket(local_socket.value());
  if (listen_result != EXIT_SUCCESS) {
    std::cerr << "Error (" << errno
              << ") in ListeningSocket(): " << std::strerror(errno) << "\n";
    return EXIT_FAILURE;
  }
  while (true) {
    // AcceptConnection()
    sockaddr_in source_address{};
    auto connection = AcceptConnection(local_socket.value(), source_address);
    if (!connection.has_value()) {
      std::cerr << "Error (" << connection.error()
                << ") in AcceptConnection(): "
                << std::strerror(connection.error()) << "\n";
      return EXIT_FAILURE;
    }
    // OpenFile()
    // ReadFile()
    auto mapped_document = MappedFile(options.value().document_name);
    std::string_view header;
    // ShowResponse()
    // SendResponse()
    if (!mapped_document.has_value()) {
      auto error = mapped_document.error();
      switch (error) {
        case EACCES:
          SendResponse(connection.value(), "403 Forbidden");
          std::cerr << "Error (" << error
                    << ") in MappedFile(): " << std::strerror(error) << "\n";
          break;
        case ENOENT:
          SendResponse(connection.value(), "404 Not Found");
          std::cerr << "Error (" << error
                    << ") in MappedFile(): " << std::strerror(error) << "\n";
          break;
        default:
          std::cerr << "Error (" << error
                    << ") in MappedFile(): " << std::strerror(error) << "\n";
          return EXIT_FAILURE;
      }
    } else {
      SafeMap body = std::move(mapped_document.value());
      int response = SendResponse(
          connection.value(), std::format("Content-Size: {}", body.get_size()),
          body.get_sv());
      if (response == ECONNRESET) {
        SendResponse(connection.value(), "409 Connection Reset");
        std::cerr << "Error (" << response
                  << ") in SendResponse(): " << std::strerror(response) << "\n";
      } else if (response != EXIT_SUCCESS) {
        std::cerr << "Error (" << response
                  << ") in SendResponse(): " << std::strerror(response) << "\n";
        return EXIT_FAILURE;
      }
    }
  }
  return EXIT_SUCCESS;
}