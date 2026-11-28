// AUTHOR: Cristhia Adoney Cruz Delgado
// DATE: 3/04/24
// EMAIL: alu0101648293@ull.edu.es
// VERSION: 3.0
// SUBJECT: Algorithms and Data Structures
// LAB No.: 4
// STYLE: Google C++ Style Guide
// COMMENTS: 

#ifndef SLL_NODET_H_
#define SLL_NODET_H_

#include <iostream>

// Class for nodes of linked lists
template <class T> class sll_node_t {
 public:
  // constructors
  sll_node_t(void) : data_(), next_(NULL) {}  // default constructor
  sll_node_t(const T& data) : data_(data), next_(NULL) {} // constructor

  // destructor
  ~sll_node_t(void) {};

  // getters & setters
  sll_node_t<T>* get_next(void) const { return next_; }
  void set_next(sll_node_t<T>* next) { next_ = next; }

  const T& get_data(void) const { return data_; }
  void set_data(const T& data) { data_ = data; }

  // I/O
  std::ostream& write(std::ostream& = std::cout) const;

 private:
  T data_;
  sll_node_t<T>* next_;
};


// I/O
template <class T> std::ostream& sll_node_t<T>::write(std::ostream& os) const  {
  os << data_;
  return os;
}

#endif  // SLL_NODET_H_
