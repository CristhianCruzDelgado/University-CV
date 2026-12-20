/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 03: Primitive Recursive Functions
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef DERIVED_FUNCTION_H_
#define DERIVED_FUNCTION_H_

#include <memory>

#include "operation.h"
#include "primitive-recursive-function.h"

// A function defined by an operation over functions that already exist.
class DerivedFunction : public PrimitiveRecursiveFunction {
 public:
  explicit DerivedFunction(std::shared_ptr<const Operation> operation);

 private:
  Naturals compute(const Naturals&, CallCounter&) const override;

  std::shared_ptr<const Operation> operation_;
};

#endif
