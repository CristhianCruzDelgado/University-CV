// AUTHOR: Cristhian Adoney Cruz Delgado
// DATE: 13/03/2024
// EMAIL: alu0101648293@ull.edu.es
// VERSION: 1.0
// SUBJECT: Algorithms and Data Structures
// LAB No.: 3
// STYLE: Google C++ Style Guide
// COMMENTS:
// 
   
#ifndef POLYNOMIAL_H_
#define POLYNOMIAL_H_

#include <iostream>
#include <math.h>  // fabs, pow

#include "vector_t.h"
#include "sparse_vector_t.h"

// Class for polynomials based on dense vectors of doubles
class Polynomial : public vector_t<double> {
 public:
  // constructors
  Polynomial(const int n = 0) : vector_t<double>(n) {};
  Polynomial(const Polynomial& pol) : vector_t<double>(pol) {}; // copy constructor

  // destructor
  ~Polynomial() {};

  // I/O
  void Write(std::ostream& = std::cout, const double eps = EPS) const;
  
  // operations
  double Eval(const double) const;
  bool IsEqual(const Polynomial&, const double = EPS) const;
 };


// Class for polynomials based on sparse vectors
class SparsePolynomial : public sparse_vector_t {
 public:
  // constructors
  SparsePolynomial(const int n = 0) : sparse_vector_t(n) {};
  SparsePolynomial(const Polynomial& pol) : sparse_vector_t(pol) {};
  SparsePolynomial(const SparsePolynomial&);  // copy constructor

  // destructor
  ~SparsePolynomial() {};

  // I/O
  void Write(std::ostream& = std::cout) const;
  
  // operations
  double Eval(const double) const;
  bool IsEqual(const SparsePolynomial&, const double = EPS) const;
  bool IsEqual(const Polynomial&, const double = EPS) const;

  // coefficient of the monomial of degree i
  double Coefficient(const int i) const;
};

// output
void 
Polynomial::Write(std::ostream& os, const double eps) const {
  os << get_size() << ": [ ";
  bool first{true};
  for (int i{0}; i < get_size(); i++)
    if (IsNotZero(at(i), eps)) {
      os << (!first ? " + " : "") << at(i)
	 << (i > 1 ? " x^" : (i == 1) ? " x" : "");
      if (i > 1)
	os << i;
      first = false;
    }
  os << " ]" << std::endl;
}

// output stream operator
std::ostream& 
operator<<(std::ostream& os, const Polynomial& p) {
  p.Write(os);
  return os;
}

// Polynomial operations

// Evaluation of a polynomial represented by a dense vector
double 
Polynomial::Eval(const double x) const {
  double result{0.0};
  // put the code here
  for (int i = 0; i < get_size(); ++i) {
    result += get_val(i) * pow(x, i);
  }
  return result;
}

// Checks whether two polynomials represented by dense vectors are equal
bool 
Polynomial::IsEqual(const Polynomial& pol, const double eps) const {
  bool different = false;
  // put the code here
  if (get_size() != pol.get_size()) { 
    return different;
  }
  for (int i = 0; i < get_size(); ++i) {
    if (fabs(get_val(i) - pol.get_val(i)) > eps) {
      return different;
    }
  }
  return !different;
}

// copy constructor
SparsePolynomial::SparsePolynomial(const SparsePolynomial& spol) {
  *this = spol;   // calls operator= directly
}

// output
void 
SparsePolynomial::Write(std::ostream& os) const {
  os << get_n() << "(" << get_nz() << "): [ ";
  bool first{true};
  for (int i{0}; i < get_nz(); i++) {
    int inx{at(i).get_inx()};
    os << (!first ? " + " : "") << at(i).get_val()
       << (inx > 1 ? " x^" : (inx == 1) ? " x" : "");
    if (inx > 1)
      os << inx;
    first = false;
  }
  os << " ]" << std::endl;
}

// output stream operator
std::ostream& 
operator<<(std::ostream& os, const SparsePolynomial& p) {
  p.Write(os);
  return os;
}

// Polynomial operations

// Evaluation of a polynomial represented by a sparse vector
double 
SparsePolynomial::Eval(const double x) const {
  double result{0.0};
  // put the code here
  for (int i = 0; i < get_nz(); ++i) {
    result += at(i).get_val() * pow(x, at(i).get_inx());
  } 
  return result;
}

// Checks whether two polynomials represented by sparse vectors are equal
bool 
SparsePolynomial::IsEqual(const SparsePolynomial& spol, const double eps) const {
  bool different = false;
  // put the code here
  if (get_nz() != spol.get_nz()) {
    return different;
  }
  for (int i = 0; i < get_nz(); ++i) {
    if ((fabs(at(i).get_val() - spol.at(i).get_val()) >= eps) && at(i).get_inx() == spol.at(i).get_inx()) {
      return !different;
    }
  }
  return !different;
}

// Checks whether two polynomials represented by a
// sparse vector and dense vector
bool 
SparsePolynomial::IsEqual(const Polynomial& pol, const double eps) const {
  bool different = false;
  // put the code here
  return !different;
}

// coefficient of the monomial of degree i
double
SparsePolynomial::Coefficient(const int i) const {
  for (int j = 0; j < get_nz(); ++j) {
    if (at(j).get_inx() == i) {
      return at(j).get_val();
    }
  }
  return 0.0;
}

#endif  // POLYNOMIAL_H_
