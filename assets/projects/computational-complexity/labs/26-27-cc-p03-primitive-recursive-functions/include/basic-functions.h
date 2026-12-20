/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 03: Primitive Recursive Functions
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef BASIC_FUNCTIONS_H_
#define BASIC_FUNCTIONS_H_

#include <cstddef>

#include "primitive-recursive-function.h"

// Z(x) = 0
class ZeroFunction : public PrimitiveRecursiveFunction {
 public:
  ZeroFunction() : PrimitiveRecursiveFunction(1, 1) {}

 private:
  Naturals compute(const Naturals&, CallCounter&) const override;
};

// S(x) = x + 1
class SuccessorFunction : public PrimitiveRecursiveFunction {
 public:
  SuccessorFunction() : PrimitiveRecursiveFunction(1, 1) {}

 private:
  Naturals compute(const Naturals&, CallCounter&) const override;
};

// P^n_i(x1, ..., xn) = xi, with 1 <= i <= n
class ProjectionFunction : public PrimitiveRecursiveFunction {
 public:
  ProjectionFunction(std::size_t n, std::size_t i);

 private:
  Naturals compute(const Naturals&, CallCounter&) const override;

  std::size_t i_;
};

#endif
