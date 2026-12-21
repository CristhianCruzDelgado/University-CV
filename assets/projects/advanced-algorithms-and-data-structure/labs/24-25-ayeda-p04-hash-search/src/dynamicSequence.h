/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 4: hash search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 25/3/2025
 * File dynamicSequence.h: header file.
 */

#ifndef DYNAMICSEQUENCE_H_
#define DYNAMICSEQUENCE_H_

#include <iostream>
#include <list>

#include "DispersionFunction.h"
#include "ExplorationFunction.h"
#include "Sequence.h"

template <class Key>
class dynamicSequence;

template <class K>
std::ostream& operator<<(std::ostream&, const dynamicSequence<K>&);

template <class Key>
class dynamicSequence : public Sequence<Key> {
 public:
  dynamicSequence() : list_() {}
  bool search(const Key&) const;
  bool insert(const Key&);

  friend std::ostream& operator<< <>(std::ostream&,
                                     const dynamicSequence<Key>&);

  std::ostream& write(std::ostream&) const;

 private:
  std::list<Key> list_;
};

template <class Key>
bool dynamicSequence<Key>::search(const Key& key) const {
  if (list_.empty()) {
    return false;
  }
  for (auto& pos : list_) {
    if (pos == key) {
      return true;
    }
  }
  return false;
}

template <class Key>
bool dynamicSequence<Key>::insert(const Key& key) {
  list_.push_back(key);
  return true;
}

template <class Key>
std::ostream& operator<<(std::ostream& os,
                         const dynamicSequence<Key>& dynamic_sequence) {
  for (auto& key : dynamic_sequence.list_) {
    os << key << " ";
  }
  return os;
}

template <class Key>
std::ostream& dynamicSequence<Key>::write(std::ostream& os) const {
  os << *this;
  return os;
}

#endif