/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 03: Primitive Recursive Functions
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "derived-function.h"

#include <utility>

DerivedFunction::DerivedFunction(std::shared_ptr<const Operation> operation)
    : PrimitiveRecursiveFunction(operation->getInputSize(),
                                 operation->getOutputSize()),
      operation_(std::move(operation)) {}

Naturals DerivedFunction::compute(const Naturals& arguments,
                                  CallCounter& counter) const {
  return operation_->apply(*this, arguments, counter);
}
