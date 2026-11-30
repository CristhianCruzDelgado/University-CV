/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 6: trees (ADT)
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 29/4/2025
 * File AB.h: header file.
 * AB (binary tree)
 * Defined as a tree of degree 2,
 * that is, every node has 2 pointers
 */

#ifndef AB_H_
#define AB_H_

#include <iostream>
#include <limits>
#include <queue>
#include <sstream>

#include "NodeB.h"

template <class Key>
class AB;

template <class K>
std::istream& operator>>(std::istream&, AB<K>&);

template <class K>
std::ostream& operator<<(std::ostream&, const AB<K>&);

template <class Key>
class AB {
 public:
  virtual bool insert(const Key&) = 0;
  virtual bool search(const Key&) const = 0;
  virtual void inorder() const = 0;

  virtual std::istream& read(std::istream&) = 0;
  virtual std::ostream& write(std::ostream&) const = 0;

  friend std::istream& operator>> <>(std::istream&, AB<Key>&);
  friend std::ostream& operator<< <>(std::ostream&, const AB<Key>&);

 protected:
  NodeB<Key>* root_;
  explicit AB() : root_(nullptr) {}
};

template <class Key>
std::istream& operator>>(std::istream& is, AB<Key>& ab) {
  return ab.read(is);
}

template <class Key>
std::ostream& operator<<(std::ostream& os, const AB<Key>& ab) {
  return ab.write(os);
}

#endif