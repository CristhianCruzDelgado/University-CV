// AUTHOR: 
// DATE: 
// EMAIL: 
// VERSION: 2.0
// SUBJECT: Algorithms and Data Structures
// TOPIC: 5
// STYLE: Google C++ Style Guide
// COMMENTS: 

#ifndef STACKL_H_
#define STACKL_H_

#include <iostream>
#include <iomanip>
#include <cassert>

#include "dll_t.h"

// Class for stacks using a dynamic structure
template<class T> class stack_l_t {
 public:	
  // constructor
  stack_l_t(void) : l_() {}

  // destructor
  ~stack_l_t(void) {}

  // operations
  void push(const T&);
  void pop(void);
  const T& top(void) const;
  bool empty(void) const;

  // I/O	
  std::ostream& write(std::ostream& os = std::cout) const;

private:
  dll_t<T> l_;
};


// operations
template<class T> void stack_l_t<T>::push(const T& value) {
  dll_node_t<T>* node = new dll_node_t<T>(value);
  assert(node != NULL);
  l_.push_front(node);
}

template<class T> void stack_l_t<T>::pop(void) {
  assert(!empty());
  delete l_.pop_front();
}

template<class T> const T& stack_l_t<T>::top(void) const {
  assert(!empty());
  return l_.get_head()->get_data();
}

template<class T> bool stack_l_t<T>::empty(void) const {
  return l_.empty();
}

// I/O
template<class T> std::ostream& stack_l_t<T>::write(std::ostream& os) const {
  dll_node_t<T>* aux = l_.get_head();
  while (aux != NULL) { 
    os << " │ " << std::setw(2) << aux->get_data() << "  │" << std::endl;
    aux = aux->get_next();
  }
  os << " └─────┘" << std::endl;
  return os;
}


#endif  // STACKL_H_
