// AUTHOR: Cristhian Adoney Cruz Delgado
// DATE: 13/03/2024
// EMAIL: alu0101648293@ull.edu.es
// VERSION: 4.0
// SUBJECT: Algorithms and Data Structures
// LAB No.: 3
// STYLE: Google C++ Style Guide
// COMMENTS:
// 
  
#ifndef SPARSE_VECTORT_H_
#define SPARSE_VECTORT_H_

#include <iostream>
#include <math.h>  // fabs

#include "vector_t.h"
#include "pair_t.h"

#define EPS 1.0e-6

typedef pair_t<double> pair_double_t; // pair of doubles
typedef vector_t<pair_double_t> pair_vector_t; // vector of pairs of doubles

class sparse_vector_t {
 public:
  // constructors
  sparse_vector_t(const int = 0);
  sparse_vector_t(const vector_t<double>&, const double = EPS); // regular constructor
  sparse_vector_t(const sparse_vector_t&);  // copy constructor

  // assignment operator
  sparse_vector_t& operator=(const sparse_vector_t&);

  // destructor
  ~sparse_vector_t();
  
  // getters
  int get_nz(void) const;
  int get_n(void) const;

  // getters-setters
  pair_double_t& at(const int);
  pair_double_t& operator[](const int);
  
  // const getters
  const pair_double_t& at(const int) const;
  const pair_double_t& operator[](const int) const;

  // I/O
  void write(std::ostream& = std::cout) const;

 private:
  pair_vector_t pv_;  // values + indices
  int nz_;            // number of non-zero values = size of the vector
  int n_;             // size of the original vector

  bool IsNotZero(const double, const double = EPS) const;
};


bool 
IsNotZero(const double val, const double eps = EPS) {
  return fabs(val) > eps;
}

// constructor
sparse_vector_t::sparse_vector_t(const int n) : pv_(n), nz_(0), n_(n) {}

// PHASE II
// regular constructor
sparse_vector_t::sparse_vector_t(const vector_t<double>& v, const double eps) : pv_(), nz_(0), n_(0) {
  // put the code here
  n_ = v.get_size();
  for (int i = 0; i < n_; ++i) {
    if (v.at(i) != 0) {
      ++nz_;
    }
  }
  pv_.resize(nz_);
  for (int i = 0, j = 0; i < n_; ++i) {
    if (v.at(i) != 0) {
      pair_double_t pair(v.get_val(i), i);
      pv_.at(j) = pair;
      ++j;
    }
  }
}

// copy constructor
sparse_vector_t::sparse_vector_t(const sparse_vector_t& w) {
  *this = w;  // calls operator= directly
}

// assignment operator
sparse_vector_t& 
sparse_vector_t::operator=(const sparse_vector_t& w) {
  nz_ = w.get_nz();
  n_ = w.get_n();
  pv_ = w.pv_;

  return *this;
}

// destructor
sparse_vector_t::~sparse_vector_t() {}

// getters
inline int 
sparse_vector_t::get_nz() const {
  return nz_;
}

inline int 
sparse_vector_t::get_n() const {
  return n_;
}

// setter
pair_double_t& 
sparse_vector_t::at(const int i) {
  assert(i >= 0 && i < get_nz());
  return pv_[i]; // calls operator[] directly
}

// indexing operator
pair_double_t& 
sparse_vector_t::operator[](const int i) {
  return at(i);
}


// const setter
const pair_double_t& 
sparse_vector_t::at(const int i) const {
  assert(i >= 0 && i < get_nz());
  return pv_[i]; // calls operator[] directly
}

// indexing operator
const pair_double_t& 
sparse_vector_t::operator[](const int i) const {
  return at(i);
}

// output
void 
sparse_vector_t::write(std::ostream& os) const { 
  os << get_n() << "(" << get_nz() << "): [ ";
  for (int i = 0; i < get_nz(); i++)
    os << pv_[i] << " ";
	os << "]" << std::endl;
}

// output stream operator
std::ostream& 
operator<<(std::ostream& os, const sparse_vector_t& sv) {
  sv.write(os);
  return os;
}

#endif  // SPARSE_VECTORT_H_
