/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 03: Primitive Recursive Functions
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef COMPOSITION_H_
#define COMPOSITION_H_

#include "operation.h"
#include "primitive-recursive-function.h"

// Defines (g o h)(x) = g(h(x))
class Composition : public Operation {
 public:
  // Throws std::invalid_argument if g cannot take the values of h.
  Composition(FunctionPtr g, FunctionPtr h);

  Naturals apply(const PrimitiveRecursiveFunction&, const Naturals&,
                 CallCounter&) const override;

 private:
  FunctionPtr g_;
  FunctionPtr h_;
};

#endif
