/**
 * Universidad de La Laguna ULL
 * Degree: Computer Engineering
 * Signature: Design and Analysis of Algorithms
 * Practice 06: Maximum Diversity Problem
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef SOLUTION_MDP_H_
#define SOLUTION_MDP_H_

#include "solution.h"

#include <vector>

class InstanceMDP;

class SolutionMDP : public Solution {
 public:
  SolutionMDP(
    const InstanceMDP*,
    const std::vector<int>&,
    const double&
  );
  ~SolutionMDP() override = default;

  void print() const override;
  double objectiveFunction() const override;

  // getters
  const InstanceMDP* getInstanceData() const;
  int getM() const;
  int subset(const int) const;
  double getTime() const;

 private:
  const InstanceMDP* instance_data_;
  const std::vector<int> subset_;
  double time_;
};

#endif
