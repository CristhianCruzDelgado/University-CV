/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 5: sorting
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 8/4/2025
 * File Sequence.h: header file.
 */

#ifndef SEQUENCE_H_
#define SEQUENCE_H_

#include <iostream>
#include <vector>

#include "SortException.h"

template <class Key>
class Sequence;

template <class K>
std::istream& operator>>(std::istream&, Sequence<K>&);

template <class K>
std::ostream& operator<<(std::ostream&, const Sequence<K>&);

template <class Key>
class Sequence {
 public:
  virtual bool search(const Key& k) const = 0;
  virtual bool insert(const Key& k) = 0;

  virtual Key& operator[](unsigned) = 0;
  virtual const Key& operator[](unsigned) const = 0;

  friend std::istream& operator>> <>(std::istream&, Sequence<Key>&);
  friend std::ostream& operator<< <>(std::ostream&, const Sequence<Key>&);

  virtual std::istream& read(std::istream&) = 0;
  virtual std::ostream& write(std::ostream&) const = 0;
};

template <class Key>
std::istream& operator>>(std::istream& is, Sequence<Key>& sequence) {
  return sequence.read(is);
}

template <class Key>
std::ostream& operator<<(std::ostream& os, const Sequence<Key>& sequence) {
  return sequence.write(os);
}

template <class Key>
class staticSequence;

template <class K>
std::istream& operator>>(std::istream&, staticSequence<K>&);

template <class K>
std::ostream& operator<<(std::ostream&, const staticSequence<K>&);

template <class Key>
class staticSequence : public Sequence<Key> {
 public:
  staticSequence(unsigned);
  staticSequence(std::vector<Key>, unsigned);

  const unsigned size() const;

  void swap(unsigned, unsigned);

  bool search(const Key& k) const;
  bool insert(const Key& k);
  bool isFull() const;

  Key& operator[](unsigned);
  const Key& operator[](unsigned) const;

  friend std::istream& operator>> <>(std::istream&, staticSequence<Key>&);
  friend std::ostream& operator<< <>(std::ostream&, const staticSequence<Key>&);

  std::istream& read(std::istream&);
  std::ostream& write(std::ostream&) const;

 private:
  std::vector<Key> vector_;
  unsigned size_;
};

template <class Key>
staticSequence<Key>::staticSequence(unsigned size)
    : vector_(size, Key(-1)), size_(size) {
  if (size == 0) {
    throw SortZeroSizeVector();
  }
}

template <class Key>
staticSequence<Key>::staticSequence(std::vector<Key> vector, unsigned size)
    : vector_(vector), size_(size) {
  if (size == 0) {
    throw SortZeroSizeVector();
  }
}

template <class Key>
const unsigned staticSequence<Key>::size() const {
  return size_;
}

template <class Key>
void staticSequence<Key>::swap(unsigned i, unsigned j) {
  std::swap(vector_[i], vector_[j]);
}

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
    for (unsigned pos = 0; pos < size_; pos++) {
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
Key& staticSequence<Key>::operator[](unsigned position) {
  if (position >= size_) {
    throw SortException("");
  }
  return vector_[position];
}

template <class Key>
const Key& staticSequence<Key>::operator[](unsigned position) const {
  if (position >= size_) {
    throw SortException("");
  }
  return vector_[position];
}

template <class Key>
std::istream& operator>>(std::istream& is,
                         staticSequence<Key>& static_sequence) {
  static_sequence.vector_.clear();
  Key key;
  for (unsigned u = 0; u < static_sequence.size_; u++) {
    is >> key;
    static_sequence.vector_.push_back(key);
  }
  return is;
}

template <class Key>
std::istream& staticSequence<Key>::read(std::istream& is) {
  is >> *this;
  return is;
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