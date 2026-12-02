/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Algorithm Design and Analysis
 * Practice 03|04: Employee scheduling
 * Authors: 
 *   Cristhian Adoney Cruz Delgado
 *   Michelangelo Da Cruz Bochicchio
 * Emails: 
 *   alu0101648293@ull.edu.es
 *   alu0101651217@ull.edu.es
 */

#ifndef LOADER_EMPLOYEE_DAY_SHIFT_H_
#define LOADER_EMPLOYEE_DAY_SHIFT_H_

#include "../include/json.hpp"
#include "loader.h"

#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

class Instance;

class LoaderEmployeeDayShift : public Loader<Instance> {
 public:
  Instance* load(const std::string&) const;
};

#endif