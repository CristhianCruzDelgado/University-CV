/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Operating Systems 2024-2025
 * Year: 2nd
 * Project: Application Program
 * File manipulator.h: header file.
 *
 * @author Cristhian Adoney Cruz Delgado alu0101648293@ull.edu.es
 * @date 27/11/2024
 * @brief This file contains the definitions for manipulating
 * descriptor
 */

#ifndef MANIPULATOR_H_
#define MANIPULATOR_H_

#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

#include <cerrno>
#include <cstdint>
#include <cstring>
#include <expected>
#include <iostream>
#include <string>
#include <vector>

#include "safe_fd.h"
#include "safe_map.h"

std::expected<SafeMap, int> MappedFile(const std::string&, const bool&, const bool&);

std::expected<SafeFD, int> OpenFile(const std::string&, int, mode_t mode = 0);

std::expected<SafeMap, int> ReadFile(void* ptr = nullptr, off_t size = 0,
                                     int flag1 = 0, int flag2 = 0, int fd = 0,
                                     mode_t mode = 0);

#endif