/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 6: trees (ADT)
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 29/4/2025
 * File ABB.h: header file.
 * ABB (binary search tree)
 * AB where the root value of each branch is
 * greater than that of its left subtree
 * and less than that of its right subtree
 */

#ifndef ABB_H_
#define ABB_H_

#include "AB.h"

template <class Key>
class ABB;

template <class K>
std::istream& operator>>(std::istream&, ABB<K>&);

template <class K>
std::ostream& operator<<(std::ostream&, const ABB<K>&);

template <class Key>
class ABB : public AB<Key> {
 public:
  ABB();
  ~ABB();
  void destructor(NodeB<Key>*);

  bool insert(const Key&);
  bool insert(NodeB<Key>*&, const Key&);

  bool search(const Key&) const;
  bool search(NodeB<Key>*, const Key&) const;

  void inorder() const;
  void inorder(NodeB<Key>*) const;

  std::istream& read(std::istream&);
  std::ostream& write(std::ostream&) const;

  friend std::istream& operator>> <>(std::istream&, ABB<Key>&);
  friend std::ostream& operator<< <>(std::ostream&, const ABB<Key>&);
};

template <class Key>
ABB<Key>::ABB() {}

template <class Key>
ABB<Key>::~ABB() {
  destructor(this->root_);
}

template <class Key>
void ABB<Key>::destructor(NodeB<Key>* node) {
  if (node == nullptr) return;
  destructor(node->l());
  destructor(node->r());
  delete node;
}

template <class Key>
bool ABB<Key>::insert(const Key& k) {
  return insert(this->root_, k);
}

template <class Key>
bool ABB<Key>::insert(NodeB<Key>*& node, const Key& k) {
  if (node == nullptr) {
    node = new NodeB<Key>(k);
    return true;
  } else if (node->data() > k) {
    return insert(node->l(), k);
  } else if (node->data() < k) {
    return insert(node->r(), k);
  }
  return false;
}

template <class Key>
bool ABB<Key>::search(const Key& k) const {
  return search(this->root_, k);
}

template <class Key>
bool ABB<Key>::search(NodeB<Key>* node, const Key& k) const {
  if (node == nullptr) return false;
  if (node->data() == k) return true;
  if (node->data() > k)
    return search(node->l(), k);
  else
    return search(node->r(), k);
  return false;
}

template <class Key>
void ABB<Key>::inorder() const {
  if (this->root_ == nullptr) {
    std::cout << "[.]";
    return;
  }
  inorder(this->root_);
}

template <class Key>
void ABB<Key>::inorder(NodeB<Key>* node) const {
  if (node == nullptr) return;
  inorder(node->l());
  std::cout << node->data() << " ";
  inorder(node->r());
}

template <class Key>
std::istream& ABB<Key>::read(std::istream& is) {
  is >> *this;
  return is;
}

template <class Key>
std::ostream& ABB<Key>::write(std::ostream& os) const {
  os << *this;
  return os;
}

template <class Key>
std::istream& operator>>(std::istream& is, ABB<Key>& abb) {
  Key k;
  std::string string;
  if (std::getline(is, string)) {
    std::istringstream iss(string);
    while (iss >> k) abb.insert(k);
  }
  return is;
}

template <class Key>
std::ostream& operator<<(std::ostream& os, const ABB<Key>& abb) {
  if (abb.root_ == nullptr) os << "Level 0: [.]";
  std::queue<NodeB<Key>*> qnode;
  std::queue<unsigned> qlevel;
  qnode.push(abb.root_);
  qlevel.push(0);
  unsigned aux = 0;
  os << "Level 0:";
  while (!qnode.empty()) {
    NodeB<Key>* node = qnode.front();
    unsigned level = qlevel.front();
    qnode.pop();
    qlevel.pop();
    if (aux != level) {
      os << "\nLevel " << level << ":";
      aux = level;
    }
    if (node) {
      level++;
      os << " " << node->data();
      qnode.push(node->l());
      qlevel.push(level);
      qnode.push(node->r());
      qlevel.push(level);
    } else {
      os << " [.]";
    }
  }
  return os;
}

#endif