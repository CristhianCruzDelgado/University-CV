// AUTHOR: Cristhian Adoney Cruz Delgado
// DATE: 13/03/2024
// EMAIL: alu0101648293@ull.edu.es
// VERSION: 3.0
// SUBJECT: Algorithms and Data Structures
// LAB No.: 3
// STYLE: Google C++ Style Guide
// COMMENTS:
// 
  
#ifndef PAIRT_H_
#define PAIRT_H_

#include <iostream>


template<class T> 
class pair_t {
 public:
  // constructors
  pair_t(void); 
  pair_t(T, int);

  // destructor
  ~pair_t(void);

  // getters & setters
  T get_val(void) const;
  int get_inx(void) const;
  void set(T, int);

  // I/O
  std::istream& read(std::istream& is = std::cin);
  std::ostream& write(std::ostream& os = std::cout) const;

 private:
  T val_;
  int inx_;
};

// constructor
template<class T> 
pair_t<T>::pair_t() : val_(), inx_(-1) {}

// regular constructor
template<class T> 
pair_t<T>::pair_t(T val, int inx) : val_(val), inx_(inx) {}

// destructor
template<class T> 
pair_t<T>::~pair_t() {}

// setter
template<class T> 
void 
pair_t<T>::set(T val, int inx) {
  val_ = val;
  inx_ = inx;
}

// getters
template<class T> 
int 
pair_t<T>::get_inx() const {
  return inx_;
}

template<class T> 
T 
pair_t<T>::get_val() const {
  return val_;
}

// input
template<class T> 
std::istream& 
pair_t<T>::read(std::istream& is) {
  return is >> inx_ >> val_;
}

// output
template<class T> 
std::ostream& 
pair_t<T>::write(std::ostream& os) const {
  return os << "(" << inx_ << ":" << val_ << ")";
}

// output stream operator
template<class T> 
std::ostream& 
operator<<(std::ostream& os, const pair_t<T>& p) {
  p.write(os);
  return os;
}

#endif  // PAIRT_H_
