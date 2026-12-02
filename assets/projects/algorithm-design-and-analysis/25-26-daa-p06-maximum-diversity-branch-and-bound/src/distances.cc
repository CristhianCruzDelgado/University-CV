#include "../include/distances.h"

namespace MDP {
  double distance(const std::vector<double>& a, const std::vector<double>& b) {
    if (a.size() != b.size()) {
      throw std::invalid_argument("Vectors must have the same dimension");
    }
    double sum = 0.0;
    for (size_t i = 0; i < a.size(); ++i) {
      double diff = a[i] - b[i];
      sum += diff * diff;
    }
    return std::sqrt(sum);
  }
}
