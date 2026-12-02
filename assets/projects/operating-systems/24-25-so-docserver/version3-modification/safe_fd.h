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

#include <unistd.h>

class SafeFD {
 public:
  explicit SafeFD(int fd) noexcept;
  explicit SafeFD() noexcept;
  SafeFD(const SafeFD&) = delete;
  SafeFD& operator=(const SafeFD&) = delete;
  SafeFD(SafeFD&& other) noexcept;
  SafeFD& operator=(SafeFD&& other) noexcept;
  ~SafeFD() noexcept;
  [[nodiscard]] bool is_valid() const noexcept;
  [[nodiscard]] int get() const noexcept;

 private:
  int fd_;
};

#endif