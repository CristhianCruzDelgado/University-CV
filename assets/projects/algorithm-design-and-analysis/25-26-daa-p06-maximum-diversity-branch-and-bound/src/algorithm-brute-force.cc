#include "../include/algorithm-brute-force.h"
#include "../include/instance-MDP.h"
#include "../include/solution-MDP.h"
#include "../include/timer.h"

AlgorithmBruteForce::AlgorithmBruteForce(const int m) : m_(m) {
  if (m < 1) {
    throw std::invalid_argument("m must be greater than 0");
  }
}

Solution* AlgorithmBruteForce::solve(const Instance* instance) const {
  if (instance == nullptr) {
    throw std::invalid_argument("Algorithm cannot be null");
  }
  const InstanceMDP* instanceMDP = dynamic_cast<const InstanceMDP*>(instance);
  if (instanceMDP == nullptr) {
    throw std::invalid_argument("Instance must be of type InstanceMDP");
  }

  const int n = instanceMDP->getN();
  if (m_ >= n) {
    throw std::invalid_argument("m must be less than n");
  }

  Timer timer;
  timer.begin();

  std::vector<int> subset;
  subset.reserve(m_);

  for (int i = 0; i < n; ++i) {
    // if (i == m) break;
    subset.push_back(i);
  }
  // ^^^ subset.size() > m
  // So we are including not feasible solutions,
  // because we want a upper bound for B&B

  timer.end();

  return new SolutionMDP(
    instanceMDP,
    subset,
    timer.elapsed()
  );
}
