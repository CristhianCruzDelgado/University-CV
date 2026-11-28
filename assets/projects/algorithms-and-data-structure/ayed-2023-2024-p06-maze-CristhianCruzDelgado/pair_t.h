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
  pair_t(int, int);

  // destructor
  ~pair_t(void);

  // getters & setters
  int get_i(void) const;
  int get_j(void) const;
  void set(int, int);

  // I/O
  std::istream& read(std::istream& is = std::cin);
  std::ostream& write(std::ostream& os = std::cout) const;

 private:
  int i_;
  int j_;
};

// constructor
template<class T> 
pair_t<T>::pair_t() : i_(0), j_(0) {}

// regular constructor
template<class T> 
pair_t<T>::pair_t(int i, int j) : i_(i), j_(j) {}

// destructor
template<class T> 
pair_t<T>::~pair_t() {}

// setter
template<class T> 
void 
pair_t<T>::set(int i, int j) {
  i_ = i;
  j_ = j;
}

// getters
template<class T> 
int 
pair_t<T>::get_i() const {
  return i_;
}

template<class T> 
int 
pair_t<T>::get_j() const {
  return j_;
}

// input
template<class T> 
std::istream& 
pair_t<T>::read(std::istream& is) {
  return is >> i_ >> j_;
}

// output
template<class T> 
std::ostream& 
pair_t<T>::write(std::ostream& os) const {
  return os << "(" << i_ << ":" << j_ << ")";
}

// output stream operator
template<class T> 
std::ostream& 
operator<<(std::ostream& os, const pair_t<T>& p) {
  p.write(os);
  return os;
}

#endif  // PAIRT_H_
