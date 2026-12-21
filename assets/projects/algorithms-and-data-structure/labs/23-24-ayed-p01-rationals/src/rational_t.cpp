// AUTHOR: Cristhian Adoney Cruz Delgado
// DATE: 14/2/24
// EMAIL: alu0101648293@ull.edu.es
// VERSION: 1.0
// SUBJECT: Algorithms and Data Structures
// LAB No.: 1
// COMMENTS: the style guidelines applied from
//           "C++ Programming Style Guidelines" are shown in []
//           https://geosoft.no/development/cppstyle.html

// style guideline [92]: multi-line comments using only "//"
// G.S.C++: Use either the // or /* */ syntax, as long as you are consistent

#include "rational_t.hpp"

rational_t::rational_t(const int n, const int d)  // constructor
{
  assert(d != 0);
  num_ = n, den_ = d;
}

// style guideline [87]: 3 blank lines between methods
// G.S.C++: 

// style guideline [83]: return type on the line before the method
// G.S.C++: Return type on the same line as the function name

int
rational_t::get_num() const  // method of the rational class
{
  return num_;
}



int
rational_t::get_den() const  // method of the rational class
{
  return den_;
}


  
void
rational_t::set_num(const int n)  // method of the rational class
{
  num_ = n;
}


  
void
rational_t::set_den(const int d)  // method of the rational class
{
  assert(d != 0);
  den_ = d;
}



double
rational_t::value() const  // method of the rational class
{ 
  return double(get_num()) / get_den();
}


// comparisons
bool
rational_t::is_equal(const rational_t& r, const double precision) const
{
  return fabs(value() - r.value()) < EPSILON;
}



bool
rational_t::is_greater(const rational_t& r, const double precision) const
{
  return (r.value() - value()) > EPSILON;
}



bool
rational_t::is_less(const rational_t& r, const double precision) const
{
  return (value() - r.value()) < EPSILON;
}


// operations
rational_t
rational_t::add(const rational_t& r)
{
  int num = get_num() * r.get_den() + get_den() * r.get_num();
  int den = get_den() * r.get_den();
  return rational_t(num, den);
}



rational_t
rational_t::subtract(const rational_t& r)
{
  int num = get_num() * r.get_den() - get_den() * r.get_num();
  int den = get_den() * r.get_den();
  return rational_t(num, den);
}



rational_t
rational_t::multiply(const rational_t& r)
{
  int num = get_num() * r.get_num();
  int den = get_den() * r.get_den();
  return rational_t(num, den);
}



rational_t
rational_t::divide(const rational_t& r)
{
  int num = get_num() * r.get_den();
  int den = get_den() * r.get_num();
  return rational_t(num, den);
}



// checks whether a rational is an integer
bool
rational_t::is_integer() const
{
  return get_num() % get_den() == 0;
}


// I/O
void
rational_t::write(ostream& os) const  // method of the rational class
{
  os << get_num() << "/" << get_den() << "=" << value() << endl;  // screen output
}



void 
rational_t::read(istream& is)  // method of the rational class
{
  cout << "Numerator? ";  // screen output
  is >> num_;  // keyboard input
  cout << "Denominator? ";  // screen output
  is >> den_;  // keyboard input
  assert(den_ != 0);
}