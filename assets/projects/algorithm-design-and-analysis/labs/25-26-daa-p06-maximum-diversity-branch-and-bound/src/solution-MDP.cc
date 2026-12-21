#include "../include/solution-MDP.h"
#include "../include/instance-MDP.h"
#include "../include/distances.h"
#include "../include/table1.h"

SolutionMDP::SolutionMDP(
  const InstanceMDP* instance_data,
  const std::vector<int>& subset,
  const double& time
) : 
  instance_data_(instance_data), 
  subset_(subset), 
  time_(time) {}

void SolutionMDP::print() const {
  const Table1 table1(this);
  table1.displayOnConsole();    
}

double SolutionMDP::objectiveFunction() const {
  if (instance_data_ == nullptr) {
    throw std::runtime_error("Instance data not set");
  }

  double objective_value = 0.0;
  for (int i = 0; i < getM(); ++i) {
    const std::vector<double>& coords_i = instance_data_->getCoordsNode(subset_[i]);
    for (int j = 0; j < i; ++j) {
      const std::vector<double>& coords_j = instance_data_->getCoordsNode(subset_[j]);
      objective_value += MDP::distance(coords_i, coords_j);
    }
  }
  return objective_value;
}

const InstanceMDP* SolutionMDP::getInstanceData() const {
  return instance_data_;
}

int SolutionMDP::getM() const {
  return subset_.size();
}

int SolutionMDP::subset(const int i) const {
  if (i < 0 || i >= getM()) {
    throw std::out_of_range("Node index out of range");
  }
  return subset_[i];
}

double SolutionMDP::getTime() const {
  return time_;
}
