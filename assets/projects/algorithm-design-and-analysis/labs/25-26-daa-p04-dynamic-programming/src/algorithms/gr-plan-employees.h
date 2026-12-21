/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Algorithm Design and Analysis
 * Practice 03|04: Employee scheduling
 * Authors: 
 *   Cristhian Adoney Cruz Delgado
 *   Michelangelo Da Cruz Bochicchio
 * Emails: 
 *   alu0101648293@ull.edu.es
 *   alu0101651217@ull.edu.es
 */

#ifndef GR_PLAN_EMPLOYEES_H_
#define GR_PLAN_EMPLOYEES_H_

#include "greedy.h"

#include <algorithm>
#include <iostream>
#include <vector>

class Instance;
class Solution;

class GrPlanEmployees : public Greedy {
 private:
  int assignmentOfEmployee(int, const std::vector<std::vector<std::vector<bool>>>&) const;
  Solution* solve(Instance*, int) const override;
};

#endif