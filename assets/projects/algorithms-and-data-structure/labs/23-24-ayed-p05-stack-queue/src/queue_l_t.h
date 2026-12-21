// AUTHOR: 
// DATE: 
// EMAIL: 
// VERSION: 2.0
// SUBJECT: Algorithms and Data Structures
// LAB No.: 5
// STYLE: Google C++ Style Guide
// COMMENTS: Queue ADT class implemented with a list

#ifndef QUEUE_H_
#define QUEUE_H_

#include <iostream>
#include <cassert>

#include "dll_t.h"

// Queue ADT class implemented with a list
template <class T> class queue_l_t {
 private:
  dll_t<T>    l_;

 public:
  // constructor
  queue_l_t(void) : l_() {}

  // destructor
  ~queue_l_t(void) {}

  // operations
  bool empty(void) const;
  int size(void) const;
  void push(const T& value);
  void pop(void);
  const T& front(void) const;
  const T& back(void) const;

  // I/O
  std::ostream& write(std::ostream& os = std::cout) const;
};


// operations
template<class T> bool queue_l_t<T>::empty(void) const {
  return l_.empty();
}

template<class T> int queue_l_t<T>::size(void) const {
  return l_.get_size();	
}

template<class T> void queue_l_t<T>::push(const T& value) {
  dll_node_t<T>* node = new dll_node_t<T>(value);
  assert(node != NULL);
  l_.push_front(node);
}

template<class T> void queue_l_t<T>::pop(void) {
  assert(!empty());
  delete l_.pop_back();
}

template<class T> const T& queue_l_t<T>::front(void) const {
  assert(!empty());
  return (l_.get_tail()->get_data());
}

template<class T> const T& queue_l_t<T>::back(void) const {
  assert(!empty());
  return (l_.get_head()->get_data());
}

 // I/O
template<class T> std::ostream& queue_l_t<T>::write(std::ostream& os) const {
  dll_node_t<T>* aux = l_.get_head();
  while (aux != NULL) {
    os << aux->get_data() << " ";
    aux = aux->get_next();
  }
  os << std::endl;
  return os;
}

template<class T> std::ostream& operator<<(std::ostream& os,
					   const queue_l_t<T>& q) {
  q.write(os);
  return os;
}


#endif  // QUEUE_H_
