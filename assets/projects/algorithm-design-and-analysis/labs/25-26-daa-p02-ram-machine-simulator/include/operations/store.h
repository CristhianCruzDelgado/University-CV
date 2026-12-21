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

#ifndef STORE_H_
#define STORE_H_

#include "operation.h"

class Store : public Operation {
 public:
  void execute(Ram& ram, const Operand* operand) const override;
};

#endif