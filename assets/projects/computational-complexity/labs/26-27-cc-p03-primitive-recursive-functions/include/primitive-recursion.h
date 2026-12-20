/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 03: Primitive Recursive Functions
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef PRIMITIVE_RECURSION_H_
#define PRIMITIVE_RECURSION_H_

#include "operation.h"
#include "primitive-recursive-function.h"

// Defines f by calling f itself with a smaller y:
// f(x, 0) = g(x)
// f(x, y + 1) = h(x, y, f(x, y))
class PrimitiveRecursion : public Operation {
 public:
  // Throws std::invalid_argument if the sizes of g and h do not match.
  PrimitiveRecursion(FunctionPtr g, FunctionPtr h);

  Naturals apply(const PrimitiveRecursiveFunction&, const Naturals&,
                 CallCounter&) const override;

 private:
  FunctionPtr g_;
  FunctionPtr h_;
};

#endif
