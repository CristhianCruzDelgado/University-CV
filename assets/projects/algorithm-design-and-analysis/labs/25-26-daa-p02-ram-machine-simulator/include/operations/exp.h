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

#ifndef EXP_H_
#define EXP_H_

#include "operation.h"

#include <cmath>

class Operand;

class Exp : public Operation {
 public:
  void execute(Ram& ram, const Operand* operand) const override;
};

#endif