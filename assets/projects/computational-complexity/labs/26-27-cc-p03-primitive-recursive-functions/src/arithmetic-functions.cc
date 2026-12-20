/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 03: Primitive Recursive Functions
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "arithmetic-functions.h"

#include <memory>

#include "basic-functions.h"
#include "combination.h"
#include "composition.h"
#include "primitive-recursion.h"

namespace {

// The function that each operation defines.
FunctionPtr combine(const FunctionPtr& f, const FunctionPtr& g) {
  return std::make_shared<DerivedFunction>(std::make_shared<Combination>(f, g));
}

FunctionPtr compose(const FunctionPtr& g, const FunctionPtr& h) {
  return std::make_shared<DerivedFunction>(std::make_shared<Composition>(g, h));
}

// Arguments of h in a recursion over (x, y): h(x, y, f(x, y)).
constexpr int kArgumentsOfH = 3;
constexpr int kX = 1;
constexpr int kPreviousValue = 3;

FunctionPtr projectX() {
  return std::make_shared<ProjectionFunction>(kArgumentsOfH, kX);
}

FunctionPtr projectPreviousValue() {
  return std::make_shared<ProjectionFunction>(kArgumentsOfH, kPreviousValue);
}

// h(x, y, z) = function(z, x)
FunctionPtr applyToPreviousValueAndX(const FunctionPtr& function) {
  return compose(function, combine(projectPreviousValue(), projectX()));
}

}  // namespace

// g(x) = x, h(x, y, z) = S(z)
AddFunction::AddFunction()
    : DerivedFunction(std::make_shared<PrimitiveRecursion>(
          std::make_shared<ProjectionFunction>(1, 1),
          compose(std::make_shared<SuccessorFunction>(),
                  projectPreviousValue()))) {}

// g(x) = 0, h(x, y, z) = add(z, x)
MultFunction::MultFunction()
    : DerivedFunction(std::make_shared<PrimitiveRecursion>(
          std::make_shared<ZeroFunction>(),
          applyToPreviousValueAndX(std::make_shared<AddFunction>()))) {}

// g(x) = S(Z(x)), h(x, y, z) = mult(z, x)
PowerFunction::PowerFunction()
    : DerivedFunction(std::make_shared<PrimitiveRecursion>(
          compose(std::make_shared<SuccessorFunction>(),
                  std::make_shared<ZeroFunction>()),
          applyToPreviousValueAndX(std::make_shared<MultFunction>()))) {}
