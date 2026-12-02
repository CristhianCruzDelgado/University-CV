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
#ifndef EXECUTION_CONTEXT_H
#define EXECUTION_CONTEXT_H

#include "algorithm.h"

class ExecutionContext {
 private:
  Algorithm* algorithm_;

 public:
  ExecutionContext() : algorithm_(nullptr) {}

  void SetAlgorithm(Algorithm* algorithm);
  Solution* Solve(const Instance& instance) const;
};

#endif
