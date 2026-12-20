/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 03: Primitive Recursive Functions
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "combination.h"

#include <stdexcept>
#include <utility>

Combination::Combination(FunctionPtr f, FunctionPtr g)
    : Operation(f->getInputSize(),
                                 f->getOutputSize() + g->getOutputSize()),
      f_(std::move(f)),
      g_(std::move(g)) {
  if (f_->getInputSize() != g_->getInputSize()) {
    throw std::invalid_argument(
        "Combination: both functions must take the same arguments");
  }
}

Naturals Combination::apply(const PrimitiveRecursiveFunction&,
                            const Naturals& arguments,
                            CallCounter& counter) const {
  Naturals values = f_->evaluate(arguments, counter);
  const Naturals second_values = g_->evaluate(arguments, counter);
  values.insert(values.end(), second_values.begin(), second_values.end());
  return values;
}
