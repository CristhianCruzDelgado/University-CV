/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 03: Primitive Recursive Functions
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef ARITHMETIC_FUNCTIONS_H_
#define ARITHMETIC_FUNCTIONS_H_

#include "derived-function.h"

// Each function is only its definition: a primitive recursion over a g and an h
// built from the basic functions, the operations and the previous functions.

// add(x, 0) = x
// add(x, y + 1) = S(add(x, y))
class AddFunction : public DerivedFunction {
 public:
  AddFunction();
};

// mult(x, 0) = 0
// mult(x, y + 1) = add(mult(x, y), x)
class MultFunction : public DerivedFunction {
 public:
  MultFunction();
};

// power(x, 0) = 1
// power(x, y + 1) = mult(power(x, y), x)
class PowerFunction : public DerivedFunction {
 public:
  PowerFunction();
};

#endif
