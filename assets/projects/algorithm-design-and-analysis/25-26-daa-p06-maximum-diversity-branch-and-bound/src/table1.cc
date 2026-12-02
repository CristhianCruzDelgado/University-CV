#include "../include/table1.h"
#include "../include/instance-MDP.h"
#include "../include/solution-MDP.h"

Table1::Table1(const SolutionMDP* solution) : solution_(solution) {}

void Table1::displayOnConsole() const {
  if (solution_ == nullptr) {
    throw std::runtime_error("Solution not set");
  }
  const InstanceMDP* instance_data = solution_->getInstanceData();
  if (instance_data == nullptr) {
    throw std::runtime_error("Instance not set");
  }

  const char* path = instance_data->getFilename();
  const std::filesystem::path filePath(path);
  const std::string filename = filePath.filename().string();
  const int n = instance_data->getN();
  const int k = instance_data->getK();
  const int m = solution_->getM();
  const double z = solution_->objectiveFunction();
  const double cpu = solution_->getTime();

  std::cout << "\nTable 1: Algorithm solutions\n";
  std::cout << BOLD << "\n"
            << std::setw(16) << "Filename"
            << std::setw(4) << "n"
            << std::setw(4) << "K"
            << std::setw(4) << "m"
            << std::setw(8) << "z"
            << std::setw(85) << "S"
            << std::setw(10) << "CPU Time"
            << RESET << "\n";

  std::ostringstream oss;
  oss << "{ ";
  for (int i = 0; i < m; ++i) {
    oss << solution_->subset(i) + 1 << " ";
  }
  oss << "}";

  std::cout << std::setprecision(2) << std::fixed
            << std::setw(16) << filename
            << std::setw(4) << n
            << std::setw(4) << k
            << std::setw(4) << m
            << std::setw(8) << z << " " 
            << std::left << std::setw(85) << oss.str()
            << std::right << std::setw(9) << cpu << "\n\n";
}
