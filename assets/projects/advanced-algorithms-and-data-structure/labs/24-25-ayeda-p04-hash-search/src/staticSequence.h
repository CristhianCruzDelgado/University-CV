/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 4: hash search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 25/3/2025
 * File staticSequence.h: header file.
 */

#ifndef STATICSEQUENCE_H_
#define STATICSEQUENCE_H_

#include <iostream>
#include <vector>

#include "DispersionFunction.h"
#include "ExplorationFunction.h"
#include "ScatterSearchException.h"
#include "Sequence.h"

template <class Key>
class staticSequence;

template <class K>
std::ostream& operator<<(std::ostream&, const staticSequence<K>&);

template <class Key>
class staticSequence : public Sequence<Key> {
 public:
  staticSequence(unsigned block_size)
      : vector_(block_size, Key(-1)), block_size_(block_size) {
    if (block_size == 0) {
      throw ScatterSearchZeroSizeVector();
    }
  }
  bool search(const Key& k) const;
  bool insert(const Key& k);
  bool isFull() const;

  friend std::ostream& operator<< <>(std::ostream&, const staticSequence<Key>&);

  std::ostream& write(std::ostream&) const;

 private:
  std::vector<Key> vector_;
  unsigned block_size_;
};

template <class Key>
bool staticSequence<Key>::search(const Key& key) const {
  for (auto& pos : vector_) {
    if (pos == key) {
      return true;
    }
  }
  return false;
}

template <class Key>
bool staticSequence<Key>::insert(const Key& key) {
  if (!isFull()) {
    for (unsigned pos = 0; pos < block_size_; pos++) {
      if (vector_[pos] == Key(-1)) {
        vector_[pos] = key;
        return true;
      }
    }
  }
  return false;
}

template <class Key>
bool staticSequence<Key>::isFull() const {
  return !(this->search(Key(-1)));
}

template <class Key>
std::ostream& operator<<(std::ostream& os,
                         const staticSequence<Key>& static_sequence) {
  for (auto& key : static_sequence.vector_) {
    os << key << " ";
  }
  return os;
}

template <class Key>
std::ostream& staticSequence<Key>::write(std::ostream& os) const {
  os << *this;
  return os;
}

#endif