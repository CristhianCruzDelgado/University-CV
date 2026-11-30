/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 4: hash search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 25/3/2025
 * File ScatterSearchException.h: exception handling file.
 */

#ifndef SCATTERSEARCHEXCEPTION_H_
#define SCATTERSEARCHEXCEPTION_H_

#include <exception>
#include <string>
#include <string_view>

class ScatterSearchException : public std::exception {
 public:
  ScatterSearchException(std::string_view exception) : exception_(exception) {}
  const char* what() const noexcept override { return exception_.c_str(); }

 protected:
  std::string exception_;
};

class ScatterSearchBadArgs : public ScatterSearchException {
 public:
  ScatterSearchBadArgs()
      : ScatterSearchException(
            "error: ScatterSearchBadArgs\n"
            "usage:\n  ./scatter_search\n  -ts <table "
            "size>\n  -fd <function dispersion "
            "code>\n  -hash <open|close>\n  [-bs] <block "
            "size>\n  [-fe] <function exploration code>\n  "
            "-ks <keys size>\n  <output file>\n") {}
};

class ScatterSearchBadDispersionFunction : public ScatterSearchException {
 public:
  ScatterSearchBadDispersionFunction()
      : ScatterSearchException(
            "error: ScatterSearchBadDispersionFunction\n"
            "dispersion functions:\n"
            "  Module\n"
            "  BasedOnSum\n"
            "  Pseudorandom\n") {}
};

class ScatterSearchBadExplorationFunction : public ScatterSearchException {
 public:
  ScatterSearchBadExplorationFunction()
      : ScatterSearchException(
            "error: ScatterSearchBadExplorationFunction\n"
            "exploration functions:\n"
            "  Lineal\n"
            "  Quadratic\n"
            "  DoubleDispersion\n"
            "  Redispersion\n") {}
};

class ScatterSearchZeroSizeVector : public ScatterSearchException {
 public:
  ScatterSearchZeroSizeVector()
      : ScatterSearchException("error: ScatterSearchZeroSizeVector\n") {}
};

#endif