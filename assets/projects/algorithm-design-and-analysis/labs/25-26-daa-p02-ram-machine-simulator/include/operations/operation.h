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

#ifndef OPERATION_H_
#define OPERATION_H_

class Ram;
class Operand;

class Operation {
 public:
  virtual ~Operation() = default;
  virtual void execute(Ram& ram, const Operand* operand) const = 0;
};

#endif