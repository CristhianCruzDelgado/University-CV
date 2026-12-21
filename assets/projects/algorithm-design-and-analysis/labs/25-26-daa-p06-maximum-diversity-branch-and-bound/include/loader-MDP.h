/**
 * Universidad de La Laguna ULL
 * Degree: Computer Engineering
 * Signature: Design and Analysis of Algorithms
 * Practice 06: Maximum Diversity Problem
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef LOADER_MDP_H_
#define LOADER_MDP_H_

#include "loader.h"

#include <cmath>
#include <fstream>
#include <stdexcept>
#include <vector>

class LoaderMDP : public Loader {
 public:
  ~LoaderMDP() override = default;
  Instance* load(const char*) const override;
};

#endif
