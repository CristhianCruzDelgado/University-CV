/**
 * Universidad de La Laguna ULL
 * Degree: Computer Engineering
 * Signature: Design and Analysis of Algorithms
 * Practice 06: Maximum Diversity Problem
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef SOLUTION_H_
#define SOLUTION_H_

enum class TableNum;

class Solution {
 public:
  virtual ~Solution() = default;
  virtual void print() const = 0;
  virtual double objectiveFunction() const = 0;
};

#endif
