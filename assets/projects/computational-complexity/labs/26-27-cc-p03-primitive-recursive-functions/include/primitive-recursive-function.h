/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 03: Primitive Recursive Functions
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef PRIMITIVE_RECURSIVE_FUNCTION_H_
#define PRIMITIVE_RECURSIVE_FUNCTION_H_

#include <cstddef>
#include <memory>
#include <vector>

#include "call-counter.h"

using Natural = unsigned long;
using Naturals = std::vector<Natural>;

// A function f: N^n -> N^m. It is either a basic function or a function defined
// by applying an operation to other functions (DerivedFunction).
class PrimitiveRecursiveFunction {
 public:
  virtual ~PrimitiveRecursiveFunction() = default;

  // Counts the call and checks the number of arguments.
  Naturals evaluate(const Naturals& arguments, CallCounter& counter) const;

  std::size_t getInputSize() const { return input_size_; }
  std::size_t getOutputSize() const { return output_size_; }

 protected:
  PrimitiveRecursiveFunction(std::size_t input_size, std::size_t output_size)
      : input_size_(input_size), output_size_(output_size) {}

 private:
  virtual Naturals compute(const Naturals& arguments,
                           CallCounter& counter) const = 0;

  std::size_t input_size_;
  std::size_t output_size_;
};

using FunctionPtr = std::shared_ptr<const PrimitiveRecursiveFunction>;

#endif
