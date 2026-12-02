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

#ifndef TAG_H_
#define TAG_H_

#include "operand.h"

class Tag : public Operand {
 public:
  Tag(const std::string s) : tag_(s) {}
  int getOperand(const Ram& ram) const override;
 private:
  std::string tag_;
};

#endif
