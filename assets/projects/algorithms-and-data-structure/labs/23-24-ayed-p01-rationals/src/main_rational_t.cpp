// AUTHOR: Cristhian Adoney Cruz Delgado
// DATE: 14/2/24
// EMAIL: alu0101648293@ull.edu.es
// VERSION: 1.0
// SUBJECT: Algorithms and Data Structures
// LAB No.: 1
// COMMENTS: the style guidelines applied from
//           "C++ Programming Style Guidelines" are shown in []
//           https://geosoft.no/development/cppstyle.html
// BUILD: g++ -g rational_t.cpp main_rational_t.cpp -o main_rational_t

// style guideline [92]: multi-line comments using only "//"
// G.S.C++: Use either the // or /* */ syntax, as long as you are consistent

#include <iostream>
#include <cmath>

// style guideline [41]: header files grouped and separated
// G.S.C++: Separate each non-empty group with one blank line.

#include "rational_t.hpp"

using namespace std;

int main()
{
  rational_t a(1, 2), b(3), c;

  cout << "a.value()= " << a.value() << endl;  //
  cout << "b.value()= " << b.value() << endl;  // screen output
  cout << "c.value()= " << c.value() << endl;  //

  cout << "a: ";  // screen output
  a.write();
  cout << "b: ";  // screen output
  b.write();

  c.read();
  cout << "c: ";  // screen output
  c.write();

  // PHASE II
  rational_t x(1, 3), y(2, 3);

  cout << "x: ";  // screen output
  x.write();
  cout << "y: ";  // screen output
  y.write();

  cout << "x == y? " << (x.is_equal(y) ? "true" : "false") << endl;   //
  cout << "x < y? " << (x.is_greater(y) ? "true" : "false") << endl;  // screen output
  cout << "x > y? " << (x.is_less(y) ? "true" : "false") << endl;     //

  // PHASE III
  cout << "a + b: ";  // screen output
  a.add(b).write();

  cout << "b - a: ";  // screen output
  b.subtract(a).write();

  cout << "a * b: ";  // screen output
  a.multiply(b).write();

  cout << "a / b: ";  // screen output
  a.divide(b).write();

  // check whether a rational is actually an integer
  cout << "x is integer? " << (x.is_integer() ? "true" : "false") << endl;
  cout << "y is integer? " << (y.is_integer() ? "true" : "false") << endl;

  return 0;
}
