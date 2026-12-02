#include "gr-plan-employees.h" // declaration

#include "../instances/employees-days-shifts.h"
#include "../solutions/schedule.h"

int GrPlanEmployees::assignmentOfEmployee(int e, const std::vector<std::vector<std::vector<bool>>>& schedule) const {
  int count = 0;
  int numD = schedule[0].size();
  int numS = schedule[0][0].size();
  for (int d = 0; d < numD; ++d)
    for (int s = 0; s < numS; ++s)
      count += schedule[e][d][s];
  return count;
}

Solution* GrPlanEmployees::solve(Instance* I, int size) const {
  EmployeesDaysShifts* E = dynamic_cast<EmployeesDaysShifts*>(I); 
  if (!E) throw std::runtime_error("Bad pointer: instance null. PlanEmployees::solveSmall");


  // void displayOnConsoleSolveSmall() const {
  std::cout << "[TRACE] solveSmall called for " << E->getDays() << " day(s)\n";
  E->displayOnConsole();
  // }

  
  int numD = EmployeesDaysShifts::getRealSize();
  int numE = E->getEmployees().size();
  int numS = E->getShifts().size();
  std::vector<std::vector<std::vector<bool>>> sch(numE, std::vector<std::vector<bool>>(1, std::vector<bool>(numS, false)));
  for (int s = 0; s < numS; ++s) {
    int required = E->getB()[0][s];

    std::vector<std::pair<int,int>> candidates;
    for (int e = 0; e < numE; ++e) {
      if (numD - assignmentOfEmployee(e, sch) == E->getC()[e]) continue; 

      // Skip if the employee already has a shift assigned on this day
      bool alreadyWorking = false;
      for (int s2 = 0; s2 < numS; ++s2) {
        if (sch[e][0][s2]) { alreadyWorking = true; break; }
      }
      if (alreadyWorking) continue;
      
      candidates.push_back({E->getA()[e][0][s], e});
    }

    // Sort by descending satisfaction
    std::sort(candidates.begin(), candidates.end(), std::greater<>());

    int assigned = 0;
    for (std::pair<int,int>& p : candidates) {
      if (assigned == required) break;
      int e = p.second;
      sch[e][0][s] = true;
      ++assigned;
    }
  }
  return new Schedule(sch);
}