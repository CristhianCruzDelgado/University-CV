/**
 * Universidad de La Laguna ULL
 * Degree: Computer Engineering
 * Signature: Design and Analysis of Algorithms
 * Practice 06: Maximum Diversity Problem
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef INSTANCE_MDP_H_
#define INSTANCE_MDP_H_

#include "instance.h"

#include <stdexcept>
#include <vector>

class InstanceMDP : public Instance {
 public:
  InstanceMDP(
    const char*,
    const int, const int,
    const std::vector<std::vector<double>>&
  );
  ~InstanceMDP() override;

  InstanceMDP& operator=(const InstanceMDP&) = delete;

  void setAlgorithm(const Algorithm*) override;
  Solution* solve() const override;

  // getters
  const char* getFilename() const;
  int getN() const;
  int getK() const;
  const std::vector<double>& getCoordsNode(const int) const;

 private:
  const char* filename_;
  const int n_;
  const int k_;
  const std::vector<std::vector<double>> coordinates_;
  const Algorithm* algorithm_;
};

#endif
