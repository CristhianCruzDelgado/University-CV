// AUTHOR: Cristhian Adoney Cruz Delgado
// DATE: 14/2/24
// EMAIL: alu0101648293@ull.edu.es
// VERSION: 1.0

// style guideline [92]: multi-line comments using only "//"
// G.S.C++: Use either the // or /* */ syntax, as long as you are consistent

#pragma once

#include <iostream>
#include <cassert>
#include <cmath>

// style guideline [5]
// G.S.C++: Variables declared constexpr or const, whose value is fixed for the duration of the program, are named with a leading "k" followed by mixed case.

#define EPSILON 1e-6

using namespace std;

class rational_t
{
  // style guidelines [44] and [73]: "public" first, then "private"
  // G.S.C++: A class definition should usually start with a public: section, followed by protected:, then private:
public:
  rational_t(const int = 0, const int = 1);  // constructor
  ~rational_t() {}  // destructor

  // style guideline [71]: 2-space indentation
  // G.S.C++:

  // getters
  int get_num() const;  //
  int get_den() const;  // methods to access an attribute

  // setters
  void set_num(const int);  //
  void set_den(const int);  // methods to set the value of an attribute

  double value(void) const;  // method that performs the division

  // PHASE II
  bool is_equal(const rational_t&, const double precision = EPSILON) const;    //
  bool is_greater(const rational_t&, const double precision = EPSILON) const;  // comparison methods
  bool is_less(const rational_t&, const double precision = EPSILON) const;     //

  // PHASE III
  rational_t add(const rational_t&);       //
  rational_t subtract(const rational_t&);  //
  rational_t multiply(const rational_t&);  // operations between rationals
  rational_t divide(const rational_t&);    //

  void write(ostream& = cout) const;  // method to write to the screen
  void read(istream& = cin);  // method to read from the keyboard

  // checks whether a rational is actually an integer
  bool is_integer() const;

private:
  // style guideline [11]: attribute names followed by "_"
  // G.S.C++:
  int num_, den_;  // private attributes
};
