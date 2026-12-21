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

#ifndef INDIRECT_H_
#define INDIRECT_H_

#include "operand.h"

class Indirect : public Operand {
 public:
  Indirect(const int& i) : register_(i) {}
  int getOperand(const Ram& ram) const override;
  int getRegister(const Ram& ram) const override;
 private:
  int register_;
};

#endif
