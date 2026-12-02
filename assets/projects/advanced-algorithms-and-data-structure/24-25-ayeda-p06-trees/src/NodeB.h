/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 6: trees (ADT)
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 29/4/2025
 * File NodeB.h: header file.
 */

#ifndef NODEB_H_
#define NODEB_H_

template <class Key>
class NodeB {
 public:
  NodeB(Key data, NodeB<Key>* l = nullptr, NodeB<Key>* r = nullptr)
      : data_(data), l_(l), r_(r) {}
  ~NodeB() {
    delete l_;
    delete r_;
  }

  // Getters
  const Key data() const { return data_; }
  NodeB<Key>* l() const { return l_; }
  NodeB<Key>* r() const { return r_; }
  NodeB<Key>*& l() { return l_; }
  NodeB<Key>*& r() { return r_; }

  // Setters
  void set_l(NodeB<Key>* node) { l_ = node; }
  void set_r(NodeB<Key>* node) { r_ = node; }

 private:
  Key data_;
  NodeB<Key>* l_;
  NodeB<Key>* r_;
};

#endif