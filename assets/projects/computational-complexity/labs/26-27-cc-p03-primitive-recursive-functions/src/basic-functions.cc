/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 03: Primitive Recursive Functions
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "basic-functions.h"

#include <limits>
#include <stdexcept>

Naturals ZeroFunction::compute(const Naturals&, CallCounter&) const {
  return {0};
}

Naturals SuccessorFunction::compute(const Naturals& arguments,
                                    CallCounter&) const {
  if (arguments.front() == std::numeric_limits<Natural>::max()) {
    throw std::overflow_error("The successor does not fit in a Natural");
  }
  return {arguments.front() + 1};
}

ProjectionFunction::ProjectionFunction(std::size_t n, std::size_t i)
    : PrimitiveRecursiveFunction(n, 1), i_(i) {
  if (i < 1 || i > n) {
    throw std::invalid_argument("Projection: 1 <= i <= n is required");
  }
}

Naturals ProjectionFunction::compute(const Naturals& arguments,
                                     CallCounter&) const {
  return {arguments[i_ - 1]};
}
