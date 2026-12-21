#include "../include/loader-MDP.h"
#include "../include/instance-MDP.h"

Instance* LoaderMDP::load(const char* filename) const {
  std::ifstream file(filename);
  if (!file) {
    throw std::runtime_error("Bad path " + std::string(filename));
  }

  int n, k;
  file >> n >> k;
  if (n <= 0 || k <= 0) {
    throw std::runtime_error("Invalid size: " + std::to_string(n) + "x" + std::to_string(k));
  }

  std::vector<std::vector<double>> coordinates(n, std::vector<double>(k));
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < k; ++j) {
      double coordinate;
      file >> coordinate;
      coordinates[i][j] = coordinate;
    }
  }

  return new InstanceMDP(
    filename,
    n, k,
    coordinates
  );
}
