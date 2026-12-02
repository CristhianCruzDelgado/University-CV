#include "loader-algorithm.h" // declaration

#include "../algorithms/gr-plan-employees.h"
#include "../algorithms/dp-plan-employees.h"
#include "../algorithms/dc-plan-employees.h"

Algorithm* LoaderAlgorithm::load(const std::string& path) const {
  std::ifstream file(path);
  if (!file) { throw std::runtime_error("Bad input file: " + path); }

  nlohmann::json j;
  file >> j;

  return load(j);
}

Algorithm* LoaderAlgorithm::load(const nlohmann::json& j) const {
  if (j["class"] == "Greedy") {
    return new GrPlanEmployees();
  }
  else if (j["class"] == "DynamicProgramming") {
    return new DpPlanEmployees();
  }
  else if (j["class"] == "BinaryDivideAndConquer") {
    Algorithm* smallSolver = nullptr;
    if (j.contains("smallSolver")) {
        smallSolver = load(j["smallSolver"]);
    }
    return new DcPlanEmployees(smallSolver);
  }
  else {
    throw std::runtime_error("Unknown algorithm class: " + j["class"].get<std::string>());
  }
}