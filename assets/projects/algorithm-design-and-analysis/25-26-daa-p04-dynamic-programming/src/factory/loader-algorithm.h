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

#ifndef LOADER_ALGORITHM_H_
#define LOADER_ALGORITHM_H_

#include "../include/json.hpp"
#include "loader.h"

#include <fstream>
#include <stdexcept>
#include <string>

class Algorithm;

class LoaderAlgorithm : public Loader<Algorithm> {
 public:
  Algorithm* load(const std::string&) const;
 private:
  Algorithm* load(const nlohmann::json&) const;
};

#endif