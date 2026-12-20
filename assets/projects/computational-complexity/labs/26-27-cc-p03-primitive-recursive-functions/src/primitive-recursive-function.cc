/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 03: Primitive Recursive Functions
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "primitive-recursive-function.h"

#include <stdexcept>
#include <string>

Naturals PrimitiveRecursiveFunction::evaluate(const Naturals& arguments,
                                              CallCounter& counter) const {
  if (arguments.size() != input_size_) {
    throw std::invalid_argument(
        "Wrong number of arguments: expected " + std::to_string(input_size_) +
        ", got " + std::to_string(arguments.size()));
  }
  counter.recordCall();
  return compute(arguments, counter);
}
