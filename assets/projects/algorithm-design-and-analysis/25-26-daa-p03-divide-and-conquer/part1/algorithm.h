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

#ifndef ALGORITHM_H
#define ALGORITHM_H

#include "instance.h"
#include "solution.h"

class Algorithm {
 public:
  virtual ~Algorithm() = default;
  virtual Solution* Solve(const Instance& instance) const = 0;
};

#endif
