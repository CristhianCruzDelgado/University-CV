#include "../include/instance-MDP.h"
#include "../include/algorithm.h"

InstanceMDP::InstanceMDP(
  const char* filename,
  const int n, const int k,
  const std::vector<std::vector<double>>& coordinates
) : 
  filename_(filename), 
  n_(n), k_(k), 
  coordinates_(coordinates),
  algorithm_(nullptr) {}

InstanceMDP::~InstanceMDP() {
  delete algorithm_;
}

void InstanceMDP::setAlgorithm(const Algorithm* algorithm) {
  if (algorithm == nullptr) {
    throw std::invalid_argument("Algorithm cannot be null");
  }
  if (algorithm_ != nullptr) {
    delete algorithm_;
  }
  algorithm_ = algorithm;
}

Solution* InstanceMDP::solve() const {
  if (algorithm_ == nullptr) {
    throw std::runtime_error("Algorithm not set");
  }
  return algorithm_->solve(this);
}

const char* InstanceMDP::getFilename() const {
  return filename_;
}

int InstanceMDP::getN() const {
  return n_;
}

int InstanceMDP::getK() const {
  return k_;
}

const std::vector<double>& InstanceMDP::getCoordsNode(const int i) const {
  if (i < 0 || i >= n_) {
    throw std::out_of_range("Node index out of range");
  }
  return coordinates_[i];
}
