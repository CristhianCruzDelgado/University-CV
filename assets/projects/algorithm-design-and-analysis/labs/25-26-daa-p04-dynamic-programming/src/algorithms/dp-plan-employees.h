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

#ifndef DP_PLAN_EMPLOYEES_H_
#define DP_PLAN_EMPLOYEES_H_

#include "dynamic-programming.h"

class Instance;
class Solution;

class DpPlanEmployees : public DynamicProgramming {
 private:
  Solution* solve(Instance*, int) const override;
};

#endif