/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Operating Systems 2024-2025
 * Year: 2nd
 * Project: Application Program
 * File tools.h: header file.
 *
 * @author Cristhian Adoney Cruz Delgado alu0101648293@ull.edu.es
 * @date 27/11/2024
 * @brief This file contains the definitions for handling parameters, files
 * and sockets
 */

#ifndef TOOLS_H_
#define TOOLS_H_

#include <fcntl.h>
#include <netinet/in.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include <array>
#include <cerrno>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <expected>
#include <format>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

#include "safe_fd.h"
#include "safe_map.h"

// Handle parameters

enum class Args_errors { less_args, more_args, missing_args, unknown_options };

struct Program_options {
  bool show_help;
  bool show_details;
  bool default_connection;
  uint16_t port_name;
  bool default_directory;
  std::string document_path;
};

std::expected<Program_options, Args_errors> ParseArgs(int, char* argv[]);

// Handle files

std::expected<SafeMap, int> MappedFile(const std::string&);

std::expected<SafeFD, int> OpenFile(const std::string&, int, mode_t mode = 0);

std::expected<SafeMap, int> ReadFile(void*, off_t, int, int, int,
                                     mode_t mode = 0);

// Handle sockets

std::expected<SafeFD, int> MakeSocket(const uint16_t&);

int ListeningSocket(const SafeFD&);

std::expected<SafeFD, int> AcceptConnection(const SafeFD&, sockaddr_in&);

int SendResponse(const SafeFD&, std::string_view, std::string_view body = {});

// Handle requests

#define EBADREQUEST 400

std::expected<std::string, int> ReceiveRequest(const SafeFD&, size_t);

// Handle pipes and processes

struct Execute_program_error {
  int exit_code;
  int error_code;
};

struct Exec_environment {
  std::string REQUEST_PATH;
  std::string SERVER_BASEDIR;
  std::string REMOTE_PORT;
  std::string REMOTE_IP;
};

std::expected<std::string, Execute_program_error> ExecuteProgram(
    const std::string&, const Exec_environment&);

void ConfEnvs(const Exec_environment&);

std::expected<std::string, int> ReadAll(int);

#endif