/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 6: trees (ADT)
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 29/4/2025
 * File AVL.h: header file.
 * AVL (balanced binary search tree)
 * ABB where the height difference of the subtrees
 * of each branch is at most one
 */

#ifndef AVL_H_
#define AVL_H_

#include "ABB.h"
#include "NodeVL.h"

template <class Key>
class AVL;

template <class K>
std::istream& operator>>(std::istream&, AVL<K>&);

template <class K>
std::ostream& operator<<(std::ostream&, const AVL<K>&);

template <class Key>
class AVL : public ABB<Key> {
 public:
  AVL(bool);
  ~AVL();
  void destructor(NodeVL<Key>*&);

  bool insert(const Key&);
  bool insert(NodeVL<Key>*&, const Key&, bool);

  bool search(const Key&) const;
  bool search(NodeVL<Key>*, const Key&) const;

  void inorder() const;
  void inorder(NodeVL<Key>*) const;

  void rotation_l(NodeVL<Key>*&, bool&);
  void rotation_r(NodeVL<Key>*&, bool&);

  void LL(NodeVL<Key>*&);
  void LR(NodeVL<Key>*&);
  void RL(NodeVL<Key>*&);
  void RR(NodeVL<Key>*&);

  std::istream& read(std::istream&);
  std::ostream& write(std::ostream&) const;

  friend std::istream& operator>> <>(std::istream&, AVL<Key>&);
  friend std::ostream& operator<< <>(std::ostream&, const AVL<Key>&);

  bool show_trace() const { return show_trace_; }

 private:
  bool show_trace_;
};

template <class Key>
AVL<Key>::AVL(bool show_trace) : ABB<Key>(), show_trace_(show_trace) {}

template <class Key>
AVL<Key>::~AVL() {
  destructor(reinterpret_cast<NodeVL<Key>*&>(this->root_));
}

template <class Key>
void AVL<Key>::destructor(NodeVL<Key>*& node) {
  if (node == nullptr) return;
  destructor(node->l());
  destructor(node->r());
  delete node;
}

template <class Key>
bool AVL<Key>::insert(const Key& k) {
  return insert(reinterpret_cast<NodeVL<Key>*&>(this->root_), k, false);
}

template <class Key>
bool AVL<Key>::insert(NodeVL<Key>*& node, const Key& k, bool increase) {
  bool result = false;
  if (node == nullptr) {
    node = new NodeVL<Key>(k);
    increase = true;
    result = true;
  } else if (node->data() > k) {
    result = insert(node->l(), k, increase);
    if (increase) {
      if (show_trace()) std::cout << *this;
      rotation_l(node, increase);
    }
  } else if (node->data() < k) {
    result = insert(node->r(), k, increase);
    if (increase) {
      if (show_trace()) std::cout << *this;
      rotation_r(node, increase);
    }
  }
  return result;
}

template <class Key>
bool AVL<Key>::search(const Key& k) const {
  return search(reinterpret_cast<NodeVL<Key>*>(this->root_), k);
}

template <class Key>
bool AVL<Key>::search(NodeVL<Key>* node, const Key& k) const {
  if (node == nullptr) return false;
  if (node->data() == k) return true;
  if (node->data() > k)
    return search(node->l(), k);
  else
    return search(node->r(), k);
  return false;
}

template <class Key>
void AVL<Key>::inorder() const {
  if (this->root_ == nullptr) {
    std::cout << "[.]";
    return;
  }
  inorder(reinterpret_cast<NodeVL<Key>*>(this->root_));
}

template <class Key>
void AVL<Key>::inorder(NodeVL<Key>* node) const {
  if (node == nullptr) return;
  inorder(node->l());
  std::cout << node->data() << " ";
  inorder(node->r());
}

template <class Key>
void AVL<Key>::rotation_l(NodeVL<Key>*& node, bool& increase) {
  switch (node->balance()) {
    case -1: {
      node->set_balance(0);
      increase = false;
      break;
    }
    case 0: {
      node->set_balance(1);
      break;
    }
    case 1: {
      NodeVL<Key>* node1 = node->l();
      if (node1->balance() == 1)
        LL(node);
      else
        LR(node);
      increase = false;
      break;
    }
  }
}

template <class Key>
void AVL<Key>::rotation_r(NodeVL<Key>*& node, bool& increase) {
  switch (node->balance()) {
    case -1: {
      NodeVL<Key>* node1 = node->r();
      if (node1->balance() == -1)
        RR(node);
      else
        RL(node);
      increase = false;
      break;
    }
    case 0: {
      node->set_balance(-1);
      break;
    }
    case 1: {
      node->set_balance(0);
      increase = false;
      break;
    }
  }
}

template <class Key>
void AVL<Key>::LL(NodeVL<Key>*& node) {
  if (show_trace_) std::cout << "Rotation LL:\n";
  NodeVL<Key>* node1 = node->l();
  node->set_l(node1->r());
  node1->set_r(node);
  if (node1->balance() == 1) {
    node->set_balance(0);
    node1->set_balance(0);
  } else {
    node->set_balance(1);
    node1->set_balance(-1);
  }
  node = node1;
}

template <class Key>
void AVL<Key>::LR(NodeVL<Key>*& node) {
  if (show_trace_) std::cout << "Rotation LR:\n";
  NodeVL<Key>* node1 = node->l();
  NodeVL<Key>* node2 = node1->r();
  node->set_l(node2->r());
  node2->set_r(node);
  node1->set_r(node2->l());
  node2->set_l(node1);
  if (node2->balance() == -1)
    node1->set_balance(1);
  else
    node1->set_balance(0);
  if (node2->balance() == 1)
    node->set_balance(-1);
  else
    node->set_balance(0);
  node2->set_balance(0);
  node = node2;
}

template <class Key>
void AVL<Key>::RL(NodeVL<Key>*& node) {
  if (show_trace_) std::cout << "Rotation RL:\n";
  NodeVL<Key>* node1 = node->r();
  NodeVL<Key>* node2 = node1->l();
  node->set_r(node2->l());
  node2->set_l(node);
  node1->set_l(node2->r());
  node2->set_r(node1);
  if (node2->balance() == 1)
    node1->set_balance(-1);
  else
    node1->set_balance(0);
  if (node2->balance() == -1)
    node->set_balance(1);
  else
    node->set_balance(0);
  node2->set_balance(0);
  node = node2;
}

template <class Key>
void AVL<Key>::RR(NodeVL<Key>*& node) {
  if (show_trace_) std::cout << "Rotation RR:\n";
  NodeVL<Key>* node1 = node->r();
  node->set_r(node1->l());
  node1->set_l(node);
  if (node1->balance() == -1) {
    node->set_balance(0);
    node1->set_balance(0);
  } else {
    node->set_balance(-1);
    node1->set_balance(1);
  }
  node = node1;
}

template <class Key>
std::istream& AVL<Key>::read(std::istream& is) {
  is >> *this;
  return is;
}

template <class Key>
std::ostream& AVL<Key>::write(std::ostream& os) const {
  os << *this;
  return os;
}

template <class Key>
std::istream& operator>>(std::istream& is, AVL<Key>& avl) {
  Key k;
  std::string string;
  if (std::getline(is, string)) {
    std::istringstream iss(string);
    while (iss >> k) avl.insert(k);
  }
  return is;
}

template <class Key>
std::ostream& operator<<(std::ostream& os, const AVL<Key>& avl) {
  if (avl.root_ == nullptr) os << "Level 0: [.]";
  std::queue<NodeVL<Key>*> qnode;
  std::queue<unsigned> qlevel;
  qnode.push(reinterpret_cast<NodeVL<Key>*>(avl.root_));
  qlevel.push(0);
  unsigned aux = 0;
  os << "Level 0:";
  while (!qnode.empty()) {
    NodeVL<Key>* node = qnode.front();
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
      if (avl.show_trace()) os << "(" << node->balance() << ")";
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