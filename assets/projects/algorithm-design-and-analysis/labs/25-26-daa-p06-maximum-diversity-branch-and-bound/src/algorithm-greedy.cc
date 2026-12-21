#include "../include/algorithm-greedy.h"
#include "../include/instance-MDP.h"
#include "../include/solution-MDP.h"
#include "../include/distances.h"
#include "../include/timer.h"

AlgorithmGreedy::AlgorithmGreedy(const int m) : m_(m) {
  if (m < 1) {
    throw std::invalid_argument("m must be greater than 0");
  }
}

Solution* AlgorithmGreedy::solve(const Instance* instance) const {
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

  // 1
  std::vector<int> nodes(n);
  for (int i = 0; i < n; ++i) {
    nodes[i] = i;
  }

  // 2
  std::vector<int> subset;
  subset.reserve(m_);

  // 3
  std::vector<double> coords_centroid = getCoordsCentroid(nodes, instanceMDP);

  // 4
  for (int i = 0; i < m_; ++i) {                                 // 9 
    // 5 
    int farthest = -1;
    double max_distance = -1.0;
    for (const int node : nodes) {
      const std::vector<double>& coords_node = instanceMDP->getCoordsNode(node);
      const double distance = MDP::distance(coords_node, coords_centroid);
      if (distance > max_distance) {
        max_distance = distance;
        farthest = node;
      }
    }

    subset.push_back(farthest);                                   // 6
    nodes.erase(std::find(nodes.begin(), nodes.end(), farthest)); // 7
    coords_centroid = getCoordsCentroid(subset, instanceMDP);     // 8
  }

  timer.end();

  // 10
  return new SolutionMDP(
    instanceMDP,
    subset,
    timer.elapsed()
  );
}

std::vector<double> AlgorithmGreedy::getCoordsCentroid(
  const std::vector<int>& nodes, 
  const InstanceMDP* instanceMDP
) const {
  if (nodes.empty()) {
    return std::vector<double>(instanceMDP->getK(), 0.0);
  }
  const int dimension = instanceMDP->getK();
  std::vector<double> coords_centroid(dimension, 0.0);
  for (const int node : nodes) {
    const std::vector<double>& coords_node = instanceMDP->getCoordsNode(node);
    for (int d = 0; d < dimension; ++d) {
      coords_centroid[d] += coords_node[d];
    }
  }
  const double size = static_cast<double>(nodes.size());
  for (int d = 0; d < dimension; ++d) {
    coords_centroid[d] /= size;
  }
  return coords_centroid;
}
