/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 03: Primitive Recursive Functions
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef OPERATION_H_
#define OPERATION_H_

#include <cstddef>

#include "primitive-recursive-function.h"

// An operation over functions: combination, composition or primitive recursion.
// It is not a function. It holds its operands and says how the function it
// defines gets its value from them.
class Operation {
 public:
  virtual ~Operation() = default;

  // Value of the defined function f. It receives f itself because primitive
  // recursion defines f in terms of f.
  virtual Naturals apply(const PrimitiveRecursiveFunction& f,
                         const Naturals& arguments,
                         CallCounter& counter) const = 0;

  // Number of arguments and of values of the function it defines.
  std::size_t getInputSize() const { return input_size_; }
  std::size_t getOutputSize() const { return output_size_; }

 protected:
  Operation(std::size_t input_size, std::size_t output_size)
      : input_size_(input_size), output_size_(output_size) {}

 private:
  std::size_t input_size_;
  std::size_t output_size_;
};

#endif
