/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Algorithm Design and Analysis
 * Practice 03: Employee scheduling
 * Authors: 
 *   Cristhian Adoney Cruz Delgado
 *   Michelangelo Da Cruz Bochicchio
 * Emails: 
 *   alu0101648293@ull.edu.es
 *   alu0101651217@ull.edu.es
 */

#ifndef PLAN_EMPLOYEES_H_
#define PLAN_EMPLOYEES_H_

#include "divide-conquer.h"

#include <iostream>
#include <stdexcept>
#include <utility>

class Instance;
class Solution;

class DcPlanEmployees : public DivideConquer {
 public:
  DcPlanEmployees(Algorithm*);
  ~DcPlanEmployees() { delete smallSolver; }

 private:
  bool small(Instance*) const override;
  Solution* solveSmall(Instance*) const override;
  InstanceHalves divide(Instance*, int) const override;
  Solution* combine(Solution*, Solution*) const override;

  static constexpr int SMALL_SIZE = 1;
  Algorithm* smallSolver;
};

#endif