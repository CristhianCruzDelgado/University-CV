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
#include <string>
#include <string_view>

#include "safe_map.h"
#include "tools.h"

int main(int argc, char* argv[]) {
  // ParseArgs()
  auto options = ParseArgs(argc, argv);
  if (!options.has_value()) {
    switch (options.error()) {
      case Args_errors::more_args:
        std::cerr << "Error (0) in ParseArgs(): The number of args it is not "
                     "valid.\nMaximum : 7\n";
        break;
      case Args_errors::missing_args:
        std::cerr << "Error (1) in ParseArgs(): No argument provide for one or "
                     "more options.\n";
        break;
      case Args_errors::unknown_options:
        std::cerr
            << "Error (2) in ParseArgs(): One or more options are invalid.\n";
        break;
      default:
        std::cerr << "Error (?) in ParseArgs(): Other error...\n";
        break;
    }
    return EXIT_FAILURE;
  }
  if (options.value().show_help) {
    std::cout << "docserver [-v | --verbose] [-h | --help] [-p <port> | "
                 "--port <port>] [-b <path> | --base <path>]\n"
                 "NO options: The program listen on a "
                 "TCP port using sockets.\n"
                 "-h or --help: Displays a help message with usage.\n"
                 "-v or --verbose: Displays information about the "
                 "system library functions used.\n"
                 "-p or --port: Specifies the TCP port for the program to "
                 "listen incoming for connections.\n"
                 "-b or --base: Specifies the base directory for the program "
                 "to search for the files\n";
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
    std::cerr << "Error (" << listen_result
              << ") in ListeningSocket(): " << std::strerror(listen_result)
              << "\n";
    return EXIT_FAILURE;
  }
  std::string_view header = "";
  std::string request_path, path_and_document_name;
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
    // RecieveRequest()
    auto document_name = ReceiveRequest(connection.value(), 4096);
    if (!document_name.has_value()) {
      auto error = document_name.error();
      switch (error) {
        case ECONNRESET:
          std::cerr << "Error (" << error
                    << ") in ReceiveRequest(): " << std::strerror(error)
                    << "\n";
          break;
        case EBADREQUEST:
          header = "400 Bad Request";
          std::cerr << "Error (" << error
                    << ") in ReceiveRequest(): " << std::strerror(error)
                    << "\n";
          break;
        default:
          std::cerr << "Error (" << error
                    << ") in ReceiveRequest(): " << std::strerror(error)
                    << "\n";
          return EXIT_FAILURE;
      }
      // SendResponse()
      int response = SendResponse(connection.value(), header);
      if (response == ECONNRESET) {
        std::cerr << "Error (" << response
                  << ") in SendResponse(): " << std::strerror(response) << "\n";
      } else if (response != EXIT_SUCCESS) {
        std::cerr << "Error (" << response
                  << ") in SendResponse(): " << std::strerror(response) << "\n";
        return EXIT_FAILURE;
      }
      continue;
    }
    request_path = document_name.value();
    path_and_document_name = options.value().document_path + request_path;

    // PREVIOUS VERSIONS
    if (request_path.rfind("/bin", 0) == std::string::npos) {
      // OpenFile()
      // ReadFile()
      auto mapped_document = MappedFile(path_and_document_name);
      if (!mapped_document.has_value()) {
        auto error = mapped_document.error();
        switch (error) {
          case EACCES:
            header = "403 Forbidden";
            std::cerr << "Error (" << error
                      << ") in MappedFile(): " << std::strerror(error) << "\n";
            break;
          case ENOENT:
            header = "404 Not Found";
            std::cerr << "Error (" << error
                      << ") in MappedFile(): " << std::strerror(error) << "\n";
            break;
          default:
            std::cerr << "Error (" << error
                      << ") in MappedFile(): " << std::strerror(error) << "\n";
            return EXIT_FAILURE;
        }
        // SendResponse()
        int response = SendResponse(connection.value(), header);
        if (response == ECONNRESET) {
          std::cerr << "Error (" << response
                    << ") in SendResponse(): " << std::strerror(response)
                    << "\n";
        } else if (response != EXIT_SUCCESS) {
          std::cerr << "Error (" << response
                    << ") in SendResponse(): " << std::strerror(response)
                    << "\n";
          return EXIT_FAILURE;
        }
        continue;
      }
      SafeMap body = std::move(mapped_document.value());
      // SendResponse()
      int response = SendResponse(
          connection.value(), std::format("Content-Size: {}", body.get_size()),
          body.get_sv());
      if (response == ECONNRESET) {
        std::cerr << "Error (" << response
                  << ") in SendResponse(): " << std::strerror(response) << "\n";
      } else if (response != EXIT_SUCCESS) {
        std::cerr << "Error (" << response
                  << ") in SendResponse(): " << std::strerror(response) << "\n";
        return EXIT_FAILURE;
      }
      continue;
    }
    // VERSION 4
    else {
      // ExecuteProgram()
      Exec_environment envs{request_path, options.value().document_path,
                            std::to_string(options.value().port_name),
                            "127.0.0.1"};
      auto program_result = ExecuteProgram(path_and_document_name, envs);
      if (!program_result.has_value()) {
        auto error = program_result.error().exit_code;
        if (error != EXIT_SUCCESS) {
          header = "500 Internal Server Error";
          std::cerr << "Error (" << error
                    << ") in ExecuteProgram(): " << std::strerror(error)
                    << "\n";
        }
        error = program_result.error().error_code;
        switch (error) {
          case EACCES:
            header = "403 Forbidden";
            std::cerr << "Error (" << error
                      << ") in ExecuteProgram(): " << std::strerror(error)
                      << "\n";
            break;
          case ENOENT:
            header = "404 Not Found";
            std::cerr << "Error (" << error
                      << ") in ExecuteProgram(): " << std::strerror(error)
                      << "\n";
            break;
          default:
            std::cerr << "Error (" << error
                      << ") in ExecuteProgram(): " << std::strerror(error)
                      << "\n";
            return EXIT_FAILURE;
        }
        // SendResponse()
        int response = SendResponse(connection.value(), header);
        if (response == ECONNRESET) {
          std::cerr << "Error (" << response
                    << ") in SendResponse(): " << std::strerror(response)
                    << "\n";
        } else if (response != EXIT_SUCCESS) {
          std::cerr << "Error (" << response
                    << ") in SendResponse(): " << std::strerror(response)
                    << "\n";
          return EXIT_FAILURE;
        }
        continue;
      }
      std::string_view body(program_result.value());
      // SendResponse()
      int response =
          SendResponse(connection.value(),
                       std::format("Content-Size: {}", body.size()), body);
      if (response == ECONNRESET) {
        std::cerr << "Error (" << response
                  << ") in SendResponse(): " << std::strerror(response) << "\n";
      } else if (response != EXIT_SUCCESS) {
        std::cerr << "Error (" << response
                  << ") in SendResponse(): " << std::strerror(response) << "\n";
        return EXIT_FAILURE;
      }
      continue;
    }
  }
  return EXIT_SUCCESS;
}