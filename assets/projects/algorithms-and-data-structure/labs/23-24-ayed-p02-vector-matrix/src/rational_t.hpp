// AUTHOR: Cristhian Adoney Cruz Delgado
// DATE: 28/02/24
// EMAIL: alu0101648293@ull.edu.es
// VERSION: 1.0
// SUBJECT: Algorithms and Data Structures
// LAB No.: 2
// COMMENTS: the style guidelines applied from
//              "C++ Programming Style Guidelines" are shown in []
//              https://geosoft.no/development/cppstyle.html

// style guideline [92]: multi-line comments using only "//"

#pragma once

#include <iostream>
#include <cassert>
#include <cmath>

// style guideline [5]
# define EPSILON 1e-6

using namespace std;

class rational_t
{
  // style guidelines [44] and [73]: "public" first, then "private"
public:
  // constructor
  rational_t(const int = 0, const int = 1);
  // destructor
  ~rational_t() {}
  
  // style guideline [71]: 2-space indentation
  
  // getters
  int get_num() const;
  int get_den() const;
  
  // setters
  void set_num(const int);
  void set_den(const int);

  // value of the rational
  double value(void) const;
  // opposite of the rational
  rational_t opposite(void) const;
  // reciprocal of the rational
  rational_t reciprocal(void) const;

  // comparisons
  bool is_equal(const rational_t&, const double precision = EPSILON) const;
  bool is_greater(const rational_t&, const double precision = EPSILON) const;
  bool is_less(const rational_t&, const double precision = EPSILON) const;

  // PHASE I: operators
  rational_t add(const rational_t&) const;
  rational_t subtract(const rational_t&) const;
  rational_t multiply(const rational_t&) const;
  rational_t divide(const rational_t&) const;

  // I/O
  void write(ostream& os = cout) const;
  void read(istream& is = cin);
  
private:
  // style guideline [11]: attribute names followed by "_"
  int num_, den_;
};

//OVERLOADS

// overload of the I/O operators
ostream& operator<<(ostream& os, const rational_t&);  // output
istream& operator>>(istream& is, rational_t&);  // input

// PHASE I: operators
rational_t operator+(const rational_t&, const rational_t&);  // addition
rational_t operator-(const rational_t&, const rational_t&);  // subtraction
rational_t operator*(const rational_t&, const rational_t&);  // multiplication
rational_t operator/(const rational_t&, const rational_t&);  // division

