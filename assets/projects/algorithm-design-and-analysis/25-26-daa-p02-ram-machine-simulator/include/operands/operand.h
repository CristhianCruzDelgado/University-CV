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

#ifndef OPERAND_H_
#define OPERAND_H_

#include <stdexcept>

class Ram;

class Operand {
 public:
  virtual ~Operand() = default;
  virtual int getOperand(const Ram& ram) const = 0;
  virtual int getRegister(const Ram& ram) const;
};

#endif
