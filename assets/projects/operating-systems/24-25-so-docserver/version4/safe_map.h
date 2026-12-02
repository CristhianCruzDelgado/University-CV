/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Operating Systems 2024-2025
 * Year: 2nd
 * Project: Application Program
 * File safe_map.h: header file.
 *
 * @author Cristhian Adoney Cruz Delgado alu0101648293@ull.edu.es
 * @date 27/11/2024
 * @brief This file contains the definitions for using memory mapping
 */

#ifndef SAFEMAP_H_
#define SAFEMAP_H_

#include <sys/mman.h>

#include <string_view>

class SafeMap {
 public:
  explicit SafeMap(void* mem, size_t size) noexcept;
  explicit SafeMap() noexcept;
  SafeMap(const SafeMap&) = delete;
  SafeMap& operator=(const SafeMap&) = delete;
  SafeMap(SafeMap&& other) noexcept;
  SafeMap& operator=(SafeMap&& other) noexcept;
  ~SafeMap() noexcept;

  [[nodiscard]] bool is_valid() const noexcept;
  [[nodiscard]] std::string_view get_sv() const noexcept;
  [[nodiscard]] size_t get_size() const noexcept;

 private:
  std::string_view sv_;
  void* mem_;
  size_t size_;
};

#endif
