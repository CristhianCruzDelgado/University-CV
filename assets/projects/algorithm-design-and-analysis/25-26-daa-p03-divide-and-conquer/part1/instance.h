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

#ifndef INSTANCE_H
#define INSTANCE_H

#include <iostream>

class Instance {
 public: 
  virtual ~Instance() = default;
  virtual void Print() const = 0;
};

#endif