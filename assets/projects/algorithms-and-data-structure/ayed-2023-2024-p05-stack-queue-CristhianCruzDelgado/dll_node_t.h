// AUTHOR: 
// DATE: 
// EMAIL: 
// VERSION: 2.0
// SUBJECT: Algorithms and Data Structures
// TOPIC: 4
// STYLE: Google C++ Style Guide
// COMMENTS: 

#ifndef DLL_NODET_H_
#define DLL_NODET_H_

#include <iostream>

// Class for nodes of doubly linked lists
template <class T> class dll_node_t {
 public:
  // constructors
  dll_node_t() : prev_(NULL), data_(), next_(NULL) {}  // default
  dll_node_t(const T& data) : prev_(NULL), data_(data), next_(NULL) {}

  // destructor
  ~dll_node_t(void) {}

  // getters & setters
  dll_node_t<T>* get_next(void) const { return next_; }
  void set_next(dll_node_t<T>* next) { next_ = next; }
  
  dll_node_t<T>* get_prev(void) const { return prev_; }
  void set_prev(dll_node_t<T>* prev) { prev_ = prev; }
  
  const T& get_data(void) const { return data_; }
  void set_data(const T& data) { data_ = data; }

  // I/O
  std::ostream& write(std::ostream& = std::cout) const;

 private:
  dll_node_t<T>* prev_;
  T data_;
  dll_node_t<T>* next_;
};

  
// I/O
template <class T> std::ostream& dll_node_t<T>::write(std::ostream& os) const {
  os << data_;
  return os;
}

#endif  // DLL_NODET_H_
