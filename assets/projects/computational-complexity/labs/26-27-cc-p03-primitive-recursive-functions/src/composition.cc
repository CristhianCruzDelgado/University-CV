/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 03: Primitive Recursive Functions
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "composition.h"

#include <stdexcept>
#include <utility>

Composition::Composition(FunctionPtr g, FunctionPtr h)
    : Operation(h->getInputSize(), g->getOutputSize()),
      g_(std::move(g)),
      h_(std::move(h)) {
  if (g_->getInputSize() != h_->getOutputSize()) {
    throw std::invalid_argument(
        "Composition: g must take as many arguments as h returns");
  }
}

Naturals Composition::apply(const PrimitiveRecursiveFunction&,
                            const Naturals& arguments,
                            CallCounter& counter) const {
  return g_->evaluate(h_->evaluate(arguments, counter), counter);
}
