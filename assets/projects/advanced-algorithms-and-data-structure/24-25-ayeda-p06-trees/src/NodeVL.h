/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 6: trees (ADT)
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 29/4/2025
 * File NodeVL.h: header file.
 */

#ifndef NODEVL_H_
#define NODEVL_H_

#include "NodeB.h"

template <class Key>
class NodeVL : public NodeB<Key> {
 public:
  NodeVL(Key data, NodeB<Key>* l = nullptr, NodeB<Key>* r = nullptr)
      : NodeB<Key>(data, r, l), b_(0) {}
  ~NodeVL() { this->NodeB<Key>::~NodeB(); }

  // Getters
  const Key data() const { return this->NodeB<Key>::data(); }
  NodeVL<Key>* l() const {
    return dynamic_cast<NodeVL<Key>*>(this->NodeB<Key>::l());
  }
  NodeVL<Key>* r() const {
    return dynamic_cast<NodeVL<Key>*>(this->NodeB<Key>::r());
  }
  NodeVL<Key>*& l() {
    return reinterpret_cast<NodeVL<Key>*&>(this->NodeB<Key>::l());
  }
  NodeVL<Key>*& r() {
    return reinterpret_cast<NodeVL<Key>*&>(this->NodeB<Key>::r());
  }
  int balance() const { return b_; }

  // Setters
  void set_l(NodeVL<Key>* node) { this->NodeB<Key>::set_l(node); }
  void set_r(NodeVL<Key>* node) { this->NodeB<Key>::set_r(node); }
  void set_balance(const int b) { b_ = b; }

 private:
  int b_;
};

#endif