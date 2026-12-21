#include <random>

#include "algorithm.h"

class Solution;

class NewAlgorithm: public Algorithm {
 private:
  Solution* solve(Instance*, int) const { return nullptr; }
  Solution* solve(Solution*) const;
};