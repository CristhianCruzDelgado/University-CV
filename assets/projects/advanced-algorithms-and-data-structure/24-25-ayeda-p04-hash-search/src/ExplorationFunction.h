/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 4: hash search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 25/3/2025
 * File ExplorationFunction.h: header file.
 */

#ifndef EXPLORATIONFUNCTION_H_
#define EXPLORATIONFUNCTION_H_

#include "DispersionFunction.h"
#include "ScatterSearchException.h"

template <class Key>
class LinealEFunction;

template <class Key>
class QuadraticEFunction;

template <class Key>
class DoubleDispersionEFunction;

template <class Key>
class RedispersionEFunction;

template <class Key>
class ExplorationFunction {
 public:
  static ExplorationFunction<Key>* create(DispersionFunction<Key>&,
                                          const char*);

  virtual unsigned operator()(const Key&, unsigned) const = 0;
};

template <class Key>
ExplorationFunction<Key>* ExplorationFunction<Key>::create(
    DispersionFunction<Key>& df, const char* array) {
  if (std::string(array) == "Lineal") {
    return new LinealEFunction<Key>();
  } else if (std::string(array) == "Quadratic") {
    return new QuadraticEFunction<Key>();
  } else if (std::string(array) == "DoubleDispersion") {
    return new DoubleDispersionEFunction<Key>(df);
  } else if (std::string(array) == "Redispersion") {
    return new RedispersionEFunction<Key>(df);
  } else {
    throw ScatterSearchBadExplorationFunction();
  }
}

template <class Key>
class LinealEFunction : public ExplorationFunction<Key> {
 public:
  LinealEFunction() {}
  unsigned operator()(const Key&, unsigned) const;
};

template <class Key>
unsigned LinealEFunction<Key>::operator()(const Key& key,
                                          unsigned attempt) const {
  return attempt;
}

template <class Key>
class QuadraticEFunction : public ExplorationFunction<Key> {
 public:
  QuadraticEFunction() {}
  unsigned operator()(const Key&, unsigned) const;
};

template <class Key>
unsigned QuadraticEFunction<Key>::operator()(const Key& key,
                                             unsigned attempt) const {
  return attempt * attempt;
}

template <class Key>
class DoubleDispersionEFunction : public ExplorationFunction<Key> {
 public:
  DoubleDispersionEFunction(DispersionFunction<Key>& df) : df_(df) {}
  unsigned operator()(const Key&, unsigned) const;

 private:
  DispersionFunction<Key>& df_;
};

template <class Key>
unsigned DoubleDispersionEFunction<Key>::operator()(const Key& key,
                                                    unsigned attempt) const {
  return df_(key) * attempt;
}

template <class Key>
class RedispersionEFunction : public ExplorationFunction<Key> {
 public:
  RedispersionEFunction(DispersionFunction<Key>& df) : df_(df) {}
  unsigned operator()(const Key&, unsigned) const;

 private:
  DispersionFunction<Key>& df_;
};

template <class Key>
unsigned RedispersionEFunction<Key>::operator()(const Key& key,
                                                unsigned attempt) const {
  srand(std::abs(key));
  return rand() * attempt;
}

#endif