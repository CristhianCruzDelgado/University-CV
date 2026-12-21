// AUTHOR: Cristhia Adoney Cruz Delgado
// DATE: 3/04/24
// EMAIL: alu0101648293@ull.edu.es
// VERSION: 2.0
// SUBJECT: Algorithms and Data Structures
// LAB No.: 4
// STYLE: Google C++ Style Guide
// COMMENTS:
// 

#ifndef SLLPOLYNOMIAL_H_
#define SLLPOLYNOMIAL_H_

#include <iostream>
#include <math.h>  // fabs, pow

#include "pair_t.h"
#include "sll_t.h"
#include "vector_t.h"

#define EPS 1.0e-6

typedef pair_t<double> pair_double_t;  // data_ field of SllPolynomial
typedef sll_node_t<pair_double_t> SllPolyNode;  // Nodes of SllPolynomial

// Class for polynomials based on singly linked lists of pairs
class SllPolynomial : public sll_t<pair_double_t> {
 public:
  // constructors
  SllPolynomial(void) : sll_t() {};
  SllPolynomial(const vector_t<double>&, const double = EPS);

  // destructor
  ~SllPolynomial() {};

  // I/O
  void Write(std::ostream& = std::cout) const;
  
  // operations
  double Eval(const double) const;
  bool IsEqual(const SllPolynomial&, const double = EPS) const;
  void Sum(const SllPolynomial&, SllPolynomial&, const double = EPS);

  // modification
  int MaxCoefficientDegree(void) const;
};


bool IsNotZero(const double val, const double eps = EPS) {
  return fabs(val) > eps;
}

// PHASE II
// constructor
SllPolynomial::SllPolynomial(const vector_t<double>& v, const double eps) {
  for (int i = v.get_size() - 1; i >= 0; i--) {
    if (IsNotZero(v.at(i), eps)) {
      pair_double_t pair(v.get_val(i), i);
      SllPolyNode* polnode = new SllPolyNode(pair);
      push_front(polnode);
    }
  }
}


// I/O
void SllPolynomial::Write(std::ostream& os) const {
  os << "[ ";
  bool first{true};
  SllPolyNode* aux{get_head()};
  while (aux != NULL) {
    int inx{aux->get_data().get_inx()};
    double val{aux->get_data().get_val()};
    if (val > 0)
      os << (!first ? " + " : "") << val;
    else
      os << (!first ? " - " : "-") << fabs(val);
    os << (inx > 1 ? " x^" : (inx == 1) ? " x" : "");
    if (inx > 1)
      os << inx;
    first = false;
    aux = aux->get_next();
  }
  os << " ]" << std::endl;
}

std::ostream& operator<<(std::ostream& os, const SllPolynomial& p) {
  p.Write(os);
  return os;
}


// Polynomial operations

// PHASE III
// Evaluation of a polynomial represented by a singly linked list
double SllPolynomial::Eval(const double x) const {
  double result{0.0};
  SllPolyNode* aux = get_head();
  while (aux != NULL) {
    result += aux->get_data().get_val() * pow(x, aux->get_data().get_inx()); 
    aux = aux->get_next();
  }  
  return result;
}

// Checks whether two polynomials represented by singly linked lists are equal
bool SllPolynomial::IsEqual(const SllPolynomial& sllpol, const double eps) const {
  bool different = false;
  SllPolyNode* aux1 = get_head();
  SllPolyNode* aux2 = sllpol.get_head();
  while (aux1 != NULL && aux2 != NULL) {
    if (fabs(aux1->get_data().get_val() - aux2->get_data().get_val()) >= eps || 
        aux1->get_data().get_inx() != aux2->get_data().get_inx()) {
      return different;
    }
    aux1 = aux1->get_next();
    aux2 = aux2->get_next();
  }
  if (aux1 != aux2) {
    return different;
  }
  return !different;
}

// PHASE IV
// Build a new polynomial: the calling polynomial plus another polynomial
void SllPolynomial::Sum(const SllPolynomial& sllpol, SllPolynomial& sllpolsum, const double eps) {
  SllPolynomial auxPol;
  SllPolyNode* aux1 = get_head();
  SllPolyNode* aux2 = sllpol.get_head();
  double sum; 
  int inx;
  while (aux1 != NULL && aux2 != NULL) {
    if (aux1->get_data().get_inx() == aux2->get_data().get_inx()) {
      sum = aux1->get_data().get_val() + aux2->get_data().get_val();
      inx = aux1->get_data().get_inx();
      aux1 = aux1->get_next();
      aux2 = aux2->get_next();
    } else {
      if (aux1->get_data().get_inx() < aux2->get_data().get_inx()) {
        sum = aux1->get_data().get_val();
        inx = aux1->get_data().get_inx();
        aux1 = aux1->get_next();
      }
      if (aux1->get_data().get_inx() > aux2->get_data().get_inx()) {
        sum = aux2->get_data().get_val();
        inx = aux2->get_data().get_inx();
        aux2 = aux2->get_next();
      }
    }
    if (IsNotZero(sum, eps)) {
      pair_double_t pair(sum, inx);
      SllPolyNode* sumNode = new SllPolyNode(pair);
      auxPol.push_front(sumNode);
    }
  }
  while (!auxPol.empty()) {
    sllpolsum.push_front(auxPol.pop_front());
  }
}

// Modification
// Go through the monomials and find which degree has the largest coefficient
int SllPolynomial::MaxCoefficientDegree(void) const {
  SllPolyNode* aux = get_head();
  double val;
  double largest_coefficient = 0;
  int largest_index;  
  while(aux != NULL) {
    val = aux->get_data().get_val();
    if (val > largest_coefficient) {
      largest_coefficient = val;
      largest_index = aux->get_data().get_inx();
    }
    aux = aux->get_next();
  }
  return largest_index;
}


#endif  // SLLPOLYNOMIAL_H_
