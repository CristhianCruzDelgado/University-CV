// AUTHOR: Cristhian Adoney Cruz Delgado
// DATE: 28/02/24
// EMAIL: alu0101648293@ull.edu.es
// VERSION: 1.0
// SUBJECT: Algorithms and Data Structures
// LAB No.: 2
// COMMENTS: the style guidelines applied from
//              "C++ Programming Style Guidelines" are shown in []
//              https://geosoft.no/development/cppstyle.html
// BUILD: g++ -g rational_t.cpp main_p2.cpp -o main_p2

// style guideline [92]: multi-line comments using only "//"

#include <iostream>
#include <cmath>

// style guideline [41]: header files grouped and separated
#include "rational_t.hpp"

#include "vector_t.hpp"

#include "matrix_t.hpp"

using namespace std;

int main()
{
  rational_t a(1, 2), b(3);

  // PHASE I
  cout << "a + b: ";
  (a+b).write();

  cout << "b - a: ";
  (b-a).write();

  cout << "a * b: ";
  (a*b).write();
  
  cout << "a / b: ";
  (a/b).write();
  
  cout << endl;
  
  // PHASE II
  vector_t<double> v, w;
  v.read(), v.write();
  w.read(), w.write();
  
  // cout << "Scalar product of vector_t<double>: " << scal_prod(v, w) << endl << endl;
  
  vector_t<rational_t> x, y;
  x.read(), x.write();
  y.read(), y.write();
  
  // cout << "Scalar product of vector_t<rational_t>: " << scal_prod(x, y) << endl << endl;
  
  
  // PHASE III
  matrix_t<double> A, B, C;
  A.read(), A.write();
  B.read(), B.write();
  
  // C.multiply(A, B);
  // cout << "Product of matrices A and B: " << endl;
  // C.write();
  
  return 0;
}