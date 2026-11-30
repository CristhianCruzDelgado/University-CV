/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 4: hash search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 25/3/2025
 * File DispersionFunction.h: header file.
 */

#ifndef DISPERSIONFUNCTION_H_
#define DISPERSIONFUNCTION_H_

#include <cmath>
#include <cstdlib>

#include "ScatterSearchException.h"

template <class Key>
class ModuleDFunction;

template <class Key>
class BasedOnSumDFunction;

template <class Key>
class PseudorandomDFunction;

template <class Key>
class DispersionFunction {
 public:
  static DispersionFunction<Key>* create(unsigned, const char*);

  virtual unsigned operator()(const Key&) const = 0;
};

template <class Key>
DispersionFunction<Key>* DispersionFunction<Key>::create(unsigned table_size,
                                                         const char* array) {
  if (std::string(array) == "Module") {
    return new ModuleDFunction<Key>(table_size);
  } else if (std::string(array) == "BasedOnSum") {
    return new BasedOnSumDFunction<Key>(table_size);
  } else if (std::string(array) == "Pseudorandom") {
    return new PseudorandomDFunction<Key>(table_size);
  } else {
    throw ScatterSearchBadDispersionFunction();
  }
}

template <class Key>
class ModuleDFunction : public DispersionFunction<Key> {
 public:
  ModuleDFunction(unsigned table_size) : table_size_(table_size) {
    if (table_size == 0) {
      throw ScatterSearchZeroSizeVector();
    }
  }
  unsigned operator()(const Key&) const;

 private:
  unsigned table_size_;
};

template <class Key>
unsigned ModuleDFunction<Key>::operator()(const Key& key) const {
  return key % table_size_;
}

template <class Key>
class BasedOnSumDFunction : public DispersionFunction<Key> {
 public:
  BasedOnSumDFunction(unsigned table_size) : table_size_(table_size) {
    if (table_size == 0) {
      throw ScatterSearchZeroSizeVector();
    }
  }
  unsigned operator()(const Key&) const;

 private:
  unsigned table_size_;
};

template <class Key>
unsigned BasedOnSumDFunction<Key>::operator()(const Key& key) const {
  unsigned sum = 0, copy = key;
  while (copy > 0) {
    sum += copy % 10;
    copy /= 10;
  }
  return sum % table_size_;
}

template <class Key>
class PseudorandomDFunction : public DispersionFunction<Key> {
 public:
  PseudorandomDFunction(unsigned table_size) : table_size_(table_size) {
    if (table_size == 0) {
      throw ScatterSearchZeroSizeVector();
    }
  }
  unsigned operator()(const Key&) const;

 private:
  unsigned table_size_;
};

template <class Key>
unsigned PseudorandomDFunction<Key>::operator()(const Key& key) const {
  srand(std::abs(key));
  return rand() % table_size_;
}

#endif