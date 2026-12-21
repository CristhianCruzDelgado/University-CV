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

#ifndef ALGORITHM_H_
#define ALGORITHM_H_

class Instance;
class Solution;

class Algorithm {
 public:
  virtual ~Algorithm() = default;
  virtual Solution* solve(Instance*, int) const = 0;
  virtual Solution* solve(Solution*) const { return nullptr; }
};

#endif