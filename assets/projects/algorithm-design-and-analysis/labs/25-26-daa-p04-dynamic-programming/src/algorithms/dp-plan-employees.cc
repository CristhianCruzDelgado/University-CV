#include "dp-plan-employees.h" // declaration

#include "../instances/employees-days-shifts.h"
#include "../solutions/schedule.h"

Solution* DpPlanEmployees::solve(Instance* I, int size) const {
  EmployeesDaysShifts* E = dynamic_cast<EmployeesDaysShifts*>(I); 
  if (!E) throw std::runtime_error("Bad pointer: instance null. PlanEmployees::solveSmall");

  int numE = E->getEmployees().size();
  int numS = E->getShifts().size();
  std::vector<std::vector<std::vector<bool>>> sch(numE, std::vector<std::vector<bool>>(1, std::vector<bool>(numS, false)));

  // Compute the total number of positions to cover per shift
  std::vector<int> slotToShift; // maps each slot to its shift
  for (int s = 0; s < numS; ++s) {
    for (int slot = 0; slot < E->getB()[0][s]; ++slot) {
      slotToShift.push_back(s);
    }
  }
  int K = slotToShift.size();

  // Create the dynamic programming table s[E][K] and initialize it to 0.
  std::vector<std::vector<int>> s(numE + 1, std::vector<int>(K + 1, 0));
  
  /**
   *  Update. s[e][k]=max(s[e - 1][k], s[e - 1][k - 1]+satisfaction(e,t)).
   *  Base case: s[0][k] = 0 and s[e][0] = 0. Start from e = 1 and k = 1.
   * */
  for (int e = 1; e <= numE; ++e) {
    for (int k = 1; k <= K; ++k) {
      s[e][k] = std::max(s[e - 1][k], s[e - 1][k - 1] + E->getA()[e - 1][0][slotToShift[k - 1]]);
    }
  }

  // Get which employees are assigned to which shift
  int e = numE, k = K;
  while (e > 0 && k > 0) {
    if (s[e][k] != s[e - 1][k]) {
      sch[e - 1][0][slotToShift[k - 1]] = true;
      --k;
    }
    --e;
  }

  return new Schedule(sch);
}