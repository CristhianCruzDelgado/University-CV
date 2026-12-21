#include "table.h"

Table::Table(Instance* I, Solution* S, double elapsedMs) : elapsedMs_(elapsedMs) {
  EmployeesDaysShifts* E = dynamic_cast<EmployeesDaysShifts*>(I);
  if (!E) throw std::runtime_error("Bad pointer: instance null. Table::Table");
  Schedule* sch = dynamic_cast<Schedule*>(S);
  if (!sch) throw std::runtime_error("Bad pointer: solution null. Table::Table");

  employeeNames_ = E->getEmployees();
  days_ = E->getDays();
  shiftNames_ = E->getShifts();
  objectiveValue_ = sch->objectiveFunction(I);
  schedule_ = sch->getSchedule(); 
}

void Table::printSchedule(const std::string& path) const {
  std::ofstream fileOut(path);
  if (!fileOut) { throw std::runtime_error("Error while creating output file"); }

  const int COL = 14;
 
  // Header: day numbers
  fileOut << "\n";
  fileOut << std::setw(COL) << " ";
  for (int d = 0; d < days_; ++d) {
    fileOut << std::setw(COL) << ("Day " + std::to_string(d + 1));
  }
  fileOut << "\n" << std::string(COL * (days_ + 1), '-') << "\n";
 
  // One row per employee
  for (int e = 0; e < employeeNames_.size(); ++e) {
    fileOut << std::setw(COL) << employeeNames_[e];
    for (int d = 0; d < days_; ++d) {
      // Collect assigned shifts for this employee on this day
      std::string cell = "";
      for (int s = 0; s < shiftNames_.size(); ++s) {
        if (schedule_[e][d][s]) {
          cell += shiftNames_[s];
        }
      }
      if (cell.empty()) cell = "REST";
      fileOut << std::setw(COL) << cell;
    }
    fileOut << "\n";
  }
  fileOut << std::string(COL * (days_ + 1), '-') << "\n\n";
}

void Table::printSummary() const {
  std::cout << "\nEmployees | Days | Shifts | Obj. value | Time (ms)\n";
  std::cout << "----------|------|--------|------------|------------\n";
  std::cout << std::setw(9)  << employeeNames_.size() << " | "
            << std::setw(4)  << days_                 << " | "
            << std::setw(6)  << shiftNames_.size()    << " | "
            << std::setw(10) << objectiveValue_       << " | "
            << std::setw(11) << elapsedMs_            << "\n";
}