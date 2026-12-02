/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 6: trees (ADT)
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 29/4/2025
 * File TreeException.h: exception handling file.
 */

#ifndef TREEEXCEPTION_H_
#define TREEEXCEPTION_H_

#include <exception>
#include <string>
#include <string_view>

class TreeException : public std::exception {
 public:
  TreeException(std::string_view exception) : exception_(exception) {}
  const char* what() const noexcept override { return exception_.c_str(); }

 protected:
  std::string exception_;
};

class TreeBadArgs : public TreeException {
 public:
  TreeBadArgs() : TreeException("error: TreeBadArgs\ntry: ./tree -help\n") {}
};

#endif