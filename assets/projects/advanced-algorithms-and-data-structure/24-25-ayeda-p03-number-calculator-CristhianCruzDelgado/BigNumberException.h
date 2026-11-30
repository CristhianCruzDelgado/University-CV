/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 3: big number calculator
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 11/3/2025
 * File BigNumberException.h: header file.
 */

#ifndef BIGNUMBEREXCEPTION_H_
#define BIGNUMBEREXCEPTION_H_

#include <exception>
#include <string>
#include <string_view>

class BigNumberException : public std::exception {
 public:
  BigNumberException(std::string_view exception) : exception_(exception) {}
  const char* what() const noexcept override { return exception_.c_str(); }

 protected:
  std::string exception_;
};

class BigNumberBadDigit : public BigNumberException {
 public:
  BigNumberBadDigit()
      : BigNumberException("BigNumber error: BigNumberBadDigit\n") {}
};

class BigNumberDivisionByZero : public BigNumberException {
 public:
  BigNumberDivisionByZero()
      : BigNumberException("BigNumber error: BigNumberDivisionByZero\n") {}
};

class BigNumberEmptyArray : public BigNumberException {
 public:
  BigNumberEmptyArray()
      : BigNumberException("BigNumber error: BigNumberEmptyArray\n") {}
};

class BigNumberEmptyStack : public BigNumberException {
 public:
  BigNumberEmptyStack()
      : BigNumberException("BigNumber error: BigNumberEmptyStack\n") {}
};

class BigNumberNoPermitedBase : public BigNumberException {
 public:
  BigNumberNoPermitedBase()
      : BigNumberException("BigNumber error: permitted base: 2, 8, 10 or 16\n") {}
};

class BigNumberInvalidOperation : public BigNumberException {
 public:
  BigNumberInvalidOperation()
      : BigNumberException("BigNumber error: BigNumberInvalidOperation\n") {}
};

#endif