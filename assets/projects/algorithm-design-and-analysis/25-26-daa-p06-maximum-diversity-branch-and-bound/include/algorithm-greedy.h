/**
 * Universidad de La Laguna ULL
 * Degree: Computer Engineering
 * Signature: Design and Analysis of Algorithms
 * Practice 06: Maximum Diversity Problem
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef ALGORITHM_GREEDY_H_
#define ALGORITHM_GREEDY_H_

#include "algorithm.h"

#include <algorithm>
#include <stdexcept>
#include <vector>

class InstanceMDP;

class AlgorithmGreedy : public Algorithm {
 public:
  AlgorithmGreedy(const int);
  ~AlgorithmGreedy() override = default;
  Solution* solve(const Instance*) const override;

  private:
   const int m_;

  std::vector<double> getCoordsCentroid(
     const std::vector<int>&, 
     const InstanceMDP*
   ) const;
};

#endif
