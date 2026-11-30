/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Operating Systems 2024-2025
 * Year: 2nd
 * Project: Application Program
 * File safeFD.h: header file.
 *
 * @author Cristhian Adoney Cruz Delgado alu0101648293@ull.edu.es
 * @date 27/11/2024
 * @brief This file contains the definitions for using the file
 * descriptor
 */

#ifndef SAFEFD_H_
#define SAFEFD_H_

class SafeFD {
 public:
  explicit SafeFD(int fd) noexcept : fd_(fd) {}
  explicit SafeFD() noexcept : fd_(-1) {}
  SafeFD(const SafeFD&) = delete;
  SafeFD& operator=(const SafeFD&) = delete;
  SafeFD(SafeFD&& other) noexcept : fd_(other.fd_) { other.fd_ = -1; }
  SafeFD& operator=(SafeFD&& other) noexcept {
    if (this != &other && fd_ != other.fd_) {
      close(fd_);
      fd_ = other.fd_;
      other.fd_ = -1;
    }
    return *this;
  }
  ~SafeFD() noexcept {
    if (fd_ >= 0) {
      close(fd_);
    }
  }
  [[nodiscard]] bool is_valid() const noexcept { return fd_ >= 0; }
  [[nodiscard]] int get() const noexcept { return fd_; }

 private:
  int fd_;
};

#endif