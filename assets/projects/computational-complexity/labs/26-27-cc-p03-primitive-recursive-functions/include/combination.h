/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 03: Primitive Recursive Functions
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef COMBINATION_H_
#define COMBINATION_H_

#include "operation.h"
#include "primitive-recursive-function.h"

// Defines (f x g)(x) = (f(x), g(x))
class Combination : public Operation {
 public:
  // Throws std::invalid_argument if f and g take different arguments.
  Combination(FunctionPtr f, FunctionPtr g);

  Naturals apply(const PrimitiveRecursiveFunction&, const Naturals&,
                 CallCounter&) const override;

 private:
  FunctionPtr f_;
  FunctionPtr g_;
};

#endif
