#include "manipulator.h"

std::expected<SafeMap, int> MappedFile(const std::string& document,
                                       const bool& show_details, const bool& check_docsize) {
  if (show_details) {
    std::cerr << "Open: \"" << document << "\"\n";
  }
  auto document_open = OpenFile(document.c_str(), O_RDONLY, 0);
  if (!document_open.has_value()) {
    return std::unexpected(errno);
  }
  SafeFD fd = std::move(document_open.value());
  off_t size = lseek(fd.get(), 0, SEEK_END);
  if (size == -1 || size == 0) {
    return std::unexpected(errno);
  } else if (check_docsize && size > 1024) {
    return std::unexpected(errno);
  }  
  if (show_details) {
    std::cerr << "Read: " << size << " bytes of \"" << document << "\"\n";
  }
  auto document_read =
      ReadFile(nullptr, size, PROT_READ, MAP_PRIVATE, fd.get(), 0);
  if (!document_read.has_value()) {
    return std::unexpected(errno);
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