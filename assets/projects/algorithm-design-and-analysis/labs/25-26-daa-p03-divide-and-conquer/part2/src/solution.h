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

#ifndef SOLUTION_H_
#define SOLUTION_H_

class Instance;

class Solution {
 public:
  virtual ~Solution() = default;
  virtual double objectiveFunction(Instance*) const = 0;
};

#endif