#include "tools.h"

Program_options options = {false,
                           false,
                           true,
                           8080,
                           true,
                           ".",
                           false,
                           0};

std::expected<Program_options, Args_errors> ParseArgs(int argc, char* argv[]) {
  std::vector<std::string> args(argv + 1, argv + argc);
  if (argc < 1) {
    return std::unexpected(Args_errors::less_args);
  }
  if (argc > 8) {
    return std::unexpected(Args_errors::more_args);
  }
  for (auto it = args.begin(); it != args.end(); it++) {
    if (*it == "-h" || *it == "--help") {
      options.show_help = true;
    } else if (*it == "-v" || *it == "--verbose") {
      options.show_details = true;
    } else if (*it == "-p" || *it == "--port") {
      if (++it != args.end()) {
        options.default_connection = false;
        options.port_name = static_cast<uint16_t>(std::stoi(*it));
      } else {
        return std::unexpected(Args_errors::missing_args);
      }
    } else if (*it == "-b" || *it == "--base") {
      if (++it != args.end()) {
        options.default_directory = false;
        options.document_path = std::string(*it);
      } else {
        return std::unexpected(Args_errors::missing_args);
      }
    } else if (*it == "-q") {
      if (++it != args.end()) {
        options.max_msg = true;
        options.bytes_send = static_cast<size_t>(std::stoi(*it));
      } else {
        return std::unexpected(Args_errors::missing_args);
      }
    } else {
      return std::unexpected(Args_errors::unknown_options);
    }
  }
  const char* port = std::getenv("DOCSERVER_PORT");
  if (port != nullptr && options.default_connection) {
    options.port_name = static_cast<uint16_t>(std::stoi(port));
  }
  const char* path = std::getenv("DOCSERVER_BASEDIR");
  if (path != nullptr && options.default_directory) {
    options.document_path = std::string(path);
  }
  return options;
}

// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

std::expected<SafeMap, int> MappedFile(const std::string& document) {
  if (options.show_details) {
    std::cerr << "Open: \"" << document << "\"\n";
  }
  auto document_open = OpenFile(document.c_str(), O_RDONLY, 0);
  if (!document_open.has_value()) {
    return std::unexpected(document_open.error());
  }
  SafeFD fd = std::move(document_open.value());
  off_t size = lseek(fd.get(), 0, SEEK_END);
  if (size == -1 || size == 0) {
    return std::unexpected(errno);
  }
  if (options.show_details) {
    std::cerr << "Read: " << size << " bytes of \"" << document << "\"\n";
  }
  auto document_read =
      ReadFile(nullptr, size, PROT_READ, MAP_PRIVATE, fd.get(), 0);
  if (!document_read.has_value()) {
    return std::unexpected(document_read.error());
  }
  return document_read;
}

std::expected<SafeFD, int> OpenFile(const std::string& document, int flag,
                                    mode_t mode) {
  int fd = open(document.c_str(), flag, mode);
  if (fd == -1) {
    return std::unexpected(errno);
  }
  return SafeFD(fd);
}

std::expected<SafeMap, int> ReadFile(void* ptr, off_t size, int flag1,
                                     int flag2, int fd, mode_t mode) {
  void* mem = mmap(ptr, static_cast<size_t>(size), flag1, flag2, fd, mode);
  if (mem == MAP_FAILED) {
    return std::unexpected(errno);
  }
  return SafeMap(mem, static_cast<size_t>(size));
}

// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

std::expected<SafeFD, int> MakeSocket(const uint16_t& port) {
  int new_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (new_socket < 0) {
    return std::unexpected(errno);
  }
  if (options.show_details) {
    std::cerr << "Socket: domain TCP/IP and type stream create\nSocket num: <"
              << new_socket << ">\n";
  }
  sockaddr_in local_address{};
  local_address.sin_family = AF_INET;
  local_address.sin_addr.s_addr = htonl(INADDR_ANY);
  local_address.sin_port = htons(static_cast<uint16_t>(port));
  int complete_socket =
      bind(new_socket, reinterpret_cast<sockaddr*>(&local_address),
           sizeof(local_address));
  if (complete_socket) {
    return std::unexpected(errno);
  }
  if (options.show_details) {
    std::cerr << "Bind: socket \"" << new_socket << "\" to port " << port
              << "\n";
  }
  return SafeFD(new_socket);
}

int ListeningSocket(const SafeFD& fd) {
  int listening = listen(fd.get(), 5);
  if (listening < 0) {
    return errno;
  }
  if (options.show_details) {
    std::cerr << "Listen: socket \"" << fd.get() << "\" listening\n";
  }
  return EXIT_SUCCESS;
}

std::expected<SafeFD, int> AcceptConnection(const SafeFD& fd,
                                            sockaddr_in& source_address) {
  socklen_t size;
  int connection =
      accept(fd.get(), reinterpret_cast<sockaddr*>(&source_address), &size);
  if (connection < 0) {
    return std::unexpected(errno);
  }
  if (options.show_details) {
    std::cerr << "Accept: bytes for socket \"" << fd.get() << "\"\n";
  }
  return SafeFD(connection);
}

int SendResponse(const SafeFD& fd, std::string_view header,
                 std::string_view body) {
  std::ostringstream stream;
  stream << header << "\n\n" << body << '\n';
  std::string message = stream.str();
  size_t length;
  if (options.max_msg) {
    length = options.bytes_send;
  } else {
    length = message.size();
  }
  ssize_t response = send(fd.get(), message.data(), length, 0);
  if (response < 0) {
    return errno;
  }
  if (options.max_msg) {
    std::string final_response = "\n";
    response = send(fd.get(), final_response.data(), final_response.size(), 0);
    if (response < 0) {
      return errno;
    }
  }
  if (options.show_details) {
    std::cerr << "Send: " << length << " bytes\n";
  }
  return EXIT_SUCCESS;
}

// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

std::expected<std::string, int> ReceiveRequest(const SafeFD& fd,
                                               size_t max_size) {
  std::string buffer;
  if (buffer.size() < max_size) {
    buffer.resize(max_size);
  }
  ssize_t request = recv(fd.get(), buffer.data(), buffer.size(), 0);
  if (request < 0) {
    return std::unexpected(errno);
  }
  std::istringstream iss(buffer);
  std::string get, document_name;
  iss >> get >> document_name;
  if (get != "GET") {
    return std::unexpected(EBADREQUEST);
  }
  if (options.show_details) {
    std::cerr << "Recv: bytes for socket \"" << fd.get() << "\"\n";
  }
  return document_name;
}