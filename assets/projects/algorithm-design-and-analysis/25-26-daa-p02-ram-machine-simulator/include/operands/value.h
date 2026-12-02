/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Algorithm Design and Analysis
 * Practice 02: RAM machine simulator
 * Authors: 
 *   Cristhian Adoney Cruz Delgado
 *   Michelangelo Da Cruz Bochicchio
 * Emails: 
 *   alu0101648293@ull.edu.es
 *   alu0101651217@ull.edu.es
 */

#ifndef VALUE_H_
#define VALUE_H_

#include "operand.h"

class Value : public Operand {
 public:
  Value(const int& i) : value_(i) {}
  int getOperand(const Ram& ram) const override { return value_; }
 private:
  int value_;
};

#endif
