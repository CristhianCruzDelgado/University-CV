/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 03: Primitive Recursive Functions
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "primitive-recursion.h"

#include <stdexcept>
#include <string>
#include <utility>

namespace {

constexpr Natural kMaxDepth = 5000;

}  // namespace

PrimitiveRecursion::PrimitiveRecursion(FunctionPtr g, FunctionPtr h)
    : Operation(g->getInputSize() + 1, g->getOutputSize()),
      g_(std::move(g)),
      h_(std::move(h)) {
  if (h_->getInputSize() != getInputSize() + getOutputSize() ||
      h_->getOutputSize() != getOutputSize()) {
    throw std::invalid_argument(
        "Primitive recursion: h must take (x, y, f(x, y)) and return f(x, y)");
  }
}

Naturals PrimitiveRecursion::apply(const PrimitiveRecursiveFunction& f,
                                   const Naturals& arguments,
                                   CallCounter& counter) const {
  const Naturals x(arguments.begin(), arguments.end() - 1);
  if (arguments.back() == 0) {
    return g_->evaluate(x, counter);
  }
  // Each level of the recursion takes stack memory, which is limited.
  if (arguments.back() > kMaxDepth) {
    throw std::length_error("The recursion is too deep: at most " +
                            std::to_string(kMaxDepth) + " levels");
  }
  const Natural y = arguments.back() - 1;
  Naturals f_arguments = x;
  f_arguments.push_back(y);
  const Naturals previous_value = f.evaluate(f_arguments, counter);
  Naturals h_arguments = f_arguments;
  h_arguments.insert(h_arguments.end(), previous_value.begin(),
                     previous_value.end());
  return h_->evaluate(h_arguments, counter);
}
