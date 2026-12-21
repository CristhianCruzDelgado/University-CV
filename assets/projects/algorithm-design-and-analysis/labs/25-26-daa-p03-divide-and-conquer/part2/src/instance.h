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

#ifndef INSTANCE_H_
#define INSTANCE_H_

class Algorithm;
class Solution;

class Instance {
 public:
  virtual ~Instance() = default;
  virtual void setAlgorithm(Algorithm*) = 0;
  virtual Solution* execute() = 0;
};

#endif