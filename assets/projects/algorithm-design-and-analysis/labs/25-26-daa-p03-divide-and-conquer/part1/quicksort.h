/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Algorithm Design and Analysis
 * Practice 03: Experimenting with divide and conquer
 * Authors: 
 *   Cristhian Adoney Cruz Delgado
 *   Michelangelo Da Cruz Bochicchio
 * Emails: 
 *   alu0101648293@ull.edu.es
 *   alu0101651217@ull.edu.es
 */

#ifndef QUICKSORT_H
#define QUICKSORT_H

#include "divide_conquer.h"
#include "sorting_instance.h"
#include "sorting_solution.h"

class QuickSort : public DivideConquer {
 private:
  mutable std::vector<int> pivot_stack_;

  bool Small(const Instance&) const override;
  Solution* SolveSmall(const Instance&) const override;
  InstanceHalves Divide(const Instance&) const override;
  Solution* Combine(Solution*, Solution*) const override;
};

#endif