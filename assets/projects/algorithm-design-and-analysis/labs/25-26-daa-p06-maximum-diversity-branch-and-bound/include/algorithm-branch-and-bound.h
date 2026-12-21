/**
 * Universidad de La Laguna ULL
 * Degree: Computer Engineering
 * Signature: Design and Analysis of Algorithms
 * Practice 06: Maximum Diversity Problem
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef ALGORITHM_BRANCH_AND_BOUND_H_
#define ALGORITHM_BRANCH_AND_BOUND_H_

#include "algorithm.h"

#include <algorithm>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <vector>

class InstanceMDP;

class AlgorithmBranchAndBound : public Algorithm {
 public:
  AlgorithmBranchAndBound(
    const int,
    const double&,
    const double&
  );
  ~AlgorithmBranchAndBound() override = default;
  Solution* solve(const Instance*) const override;

 private:
  const int m_;
  double lower_bound_;
  double upper_bound_;

  double heuristicUpperBound(const std::vector<int>&, const std::vector<int>&, 
    double, const InstanceMDP*) const;
};

#endif
