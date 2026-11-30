/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 5: sorting
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 8/4/2025
 * File SortException.h: exception handling file.
 */

#ifndef SORTEXCEPTION_H_
#define SORTEXCEPTION_H_

#include <exception>
#include <string>
#include <string_view>

class SortException : public std::exception {
 public:
  SortException(std::string_view exception) : exception_(exception) {}
  const char* what() const noexcept override { return exception_.c_str(); }

 protected:
  std::string exception_;
};

class SortBadArgs : public SortException {
 public:
  SortBadArgs()
      : SortException(
            "error: SortBadArgs\n"
            "try: ./sort -help\n") {}
};

class SortBadInput : public SortException {
 public:
  SortBadInput() : SortException("error: SortBadInput\n") {}
};

class SortZeroSizeVector : public SortException {
 public:
  SortZeroSizeVector() : SortException("error: SortZeroSizeVector\n") {}
};

class SortBadMethod : public SortException {
 public:
  SortBadMethod()
      : SortException(
            "error: SortBadMethod\n"
            "Sort Methods:\n"
            "  InsertionSort\n  SelectionSort\n  BubbleSort\n  ShakeSort\n"
            "  HeapSort\n  QuickSort\n"
            "  ShellSort\n") {}
};

#endif