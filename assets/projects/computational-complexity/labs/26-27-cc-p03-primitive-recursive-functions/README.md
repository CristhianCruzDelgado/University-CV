# Practice 03: primitive recursive functions

Computational Complexity, Universidad de La Laguna, 2026–2027.

The power function $pow(x, y) = x^y$ built only with the basic functions and the operations of combination, composition and primitive recursion. The program shows the result and the number of function calls it needed.

## Problem description

### Primitive functions

The primitive (basic) functions are the following:

- **Zero function** $Z: \mathbb{N} \rightarrow \mathbb{N}$, defined as
  $Z(x) = 0$.
- **Successor function** $S: \mathbb{N} \rightarrow \mathbb{N}$, defined as
  $S(x) = x + 1$.
- **Projection functions** $P_i^n: \mathbb{N}^n \rightarrow \mathbb{N}$, defined as
  $P_i^n(x_1, \dots, x_n) = x_i$, with $1 \le i \le n$.

### Formalization of recursion

New functions are obtained from previously defined ones through three operations, which are not functions themselves:

**Combination.** Given $h_1: \mathbb{N}^n \rightarrow \mathbb{N}^{k_1}$ and $h_2: \mathbb{N}^n \rightarrow \mathbb{N}^{k_2}$, their combination $h_1 \times h_2: \mathbb{N}^n \rightarrow \mathbb{N}^{k_1 + k_2}$ is defined as

$$(h_1 \times h_2)(\vec{x}) = (h_1(\vec{x}), h_2(\vec{x}))$$

A function $h: \mathbb{N}^n \rightarrow \mathbb{N}$ is a combination of size $1$. More than two functions are combined by nesting: $h_1 \times h_2 \times h_3 = (h_1 \times h_2) \times h_3$.

**Composition.** Given $g: \mathbb{N}^m \rightarrow \mathbb{N}$ and a single function (or combination) $h: \mathbb{N}^n \rightarrow \mathbb{N}^m$, the function $f: \mathbb{N}^n \rightarrow \mathbb{N}$ is obtained by composition if

$$f(\vec{x}) = (g \circ h)(\vec{x}) = g(h(\vec{x}))$$

When $h = h_1 \times \dots \times h_m$, this is $g(h_1(\vec{x}), \dots, h_m(\vec{x}))$.

**Primitive recursion.** Given $g: \mathbb{N}^n \rightarrow \mathbb{N}$ and $h: \mathbb{N}^{n+2} \rightarrow \mathbb{N}$, the function $f: \mathbb{N}^{n+1} \rightarrow \mathbb{N}$ is obtained by primitive recursion if

$$f(\vec{x}, 0) = g(\vec{x})$$

$$f(\vec{x}, y + 1) = h(\vec{x}, y, f(\vec{x}, y))$$

Therefore, a function is recursive if and only if it can be obtained from the primitive functions, or from recursive functions previously defined, by a finite number of applications of composition and primitive recursion.

## Design

- `PrimitiveRecursiveFunction`: base class of every function $\mathbb{N}^n \rightarrow \mathbb{N}^m$. It checks the number of arguments and counts the calls.
- `ZeroFunction`, `SuccessorFunction`, `ProjectionFunction`: the basic functions.
- `Operation`: base class of the operations. An operation is not a function: it holds functions and says how the function it defines gets its value from them.
- `Combination`, `Composition`, `PrimitiveRecursion`: the operations. `PrimitiveRecursion` gets $f(\vec{x}, y)$ with a recursive call to $f(\vec{x}, y - 1)$.
- `DerivedFunction`: a function defined by an operation. It can be an operand of another operation.
- `AddFunction`, `MultFunction`, `PowerFunction`: each one is defined by a primitive recursion that uses the previous one.
- `CallCounter`: the counter. It is passed to each evaluation, so there is no global state.

A result that does not fit in a natural number of the machine is reported as an error, and so is a recursion of more than 5000 levels, which could exhaust the stack.

## Layout

- `include/`, `src/`: the code.
- `tests/`: tests used by CTest.
- `docs/p03-assignment.pdf`: statement, in Spanish.

## Run code

Requires CMake and a C++17 compiler. From this folder:

```shell
cmake -S . -B build
cmake --build build
ctest --test-dir build   # runs the tests
./build/primitive-recursive-functions -x 2 -y 3
```

## Other information

This code was developed by:

- [Cristhian Adoney Cruz Delgado](https://github.com/CristhianCruzDelgado)

_17 October 2026_
