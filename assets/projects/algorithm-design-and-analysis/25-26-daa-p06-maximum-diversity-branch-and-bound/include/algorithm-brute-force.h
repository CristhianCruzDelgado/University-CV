/**
 * Universidad de La Laguna ULL
 * Degree: Computer Engineering
 * Signature: Design and Analysis of Algorithms
 * Practice 06: Maximum Diversity Problem
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef ALGORITHM_BRUTE_FORCE_H_
#define ALGORITHM_BRUTE_FORCE_H_

#include "algorithm.h"

#include <stdexcept>
#include <vector>

class AlgorithmBruteForce : public Algorithm {
 public:
  AlgorithmBruteForce(const int);
  ~AlgorithmBruteForce() override = default;
  Solution* solve(const Instance*) const override;
 private:
  const int m_;
};

#endif
