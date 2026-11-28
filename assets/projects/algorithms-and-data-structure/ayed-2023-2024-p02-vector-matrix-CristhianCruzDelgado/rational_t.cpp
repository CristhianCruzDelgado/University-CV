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

#include "rational_t.hpp"

rational_t::rational_t(const int n, const int d)  // constructor
{
  assert(d != 0);
  num_ = n, den_ = d;
}

// style guideline [87]: 3 blank lines between methods

// style guideline [83]: return type on the line before the method
inline
int
rational_t::get_num() const  // getter
{
  return num_;
}



inline
int
rational_t::get_den() const  // getter
{
  return den_;
}


  
void
rational_t::set_num(const int n)  // setter
{
  num_ = n;
}


  
void
rational_t::set_den(const int d)  // setter
{
  assert(d != 0);
  den_ = d;
}



inline
double
rational_t::value() const  // value of the rational
{ 
  return double(get_num()) / get_den();
}



rational_t 
rational_t::opposite() const  // opposite of the rational
{ 
  return rational_t((-1)*get_num(), get_den());
}



rational_t
rational_t::reciprocal() const  // reciprocal of the rational
{ 
  return rational_t(get_den(), get_num());
}



// comparisons
bool
rational_t::is_equal(const rational_t& r, const double precision) const
{ 
  return fabs(value() - r.value()) < precision;
}



bool
rational_t::is_greater(const rational_t& r, const double precision) const
{
  return (value() - r.value()) > precision;
}



bool
rational_t::is_less(const rational_t& r, const double precision) const
{
  return r.is_greater(*this, precision);
}


// operations
rational_t
rational_t::add(const rational_t& r) const  // addition
{
  return rational_t(get_num() * r.get_den() + get_den() * r.get_num(), 
                    get_den() * r.get_den());
}



rational_t
rational_t::subtract(const rational_t& r) const  // subtraction
{
  return add(r.opposite());
}



rational_t
rational_t::multiply(const rational_t& r) const  // multiplication
{
  return rational_t(get_num() * r.get_num(), get_den() * r.get_den());
}



rational_t
rational_t::divide(const rational_t& r) const  // division
{
  return multiply(r.reciprocal());
}


// PHASE I: operators
rational_t
operator+(const rational_t& a, const rational_t& b)  // addition
{
  return a.add(b);
}



rational_t
operator-(const rational_t& a, const rational_t& b)  // subtraction
{
  return a + b.opposite();
}


rational_t
operator*(const rational_t& a, const rational_t& b)  // multiplication
{
  return a.multiply(b);
}



rational_t
operator/(const rational_t& a, const rational_t& b)  // division
{
  return a.divide(b);
}



// I/O
void
rational_t::write(ostream& os) const  // output
{
  os << get_num() << "/" << get_den() << "=" << value() << endl;
}



void
rational_t::read(istream& is)  // input
{
  is >> num_ >> den_;
  assert(den_ != 0);
}



ostream&
operator<<(ostream& os, const rational_t& r)  // output overload
{
  r.write(os);
  return os;
}


istream&
operator>>(istream& is, rational_t& r)  // input overload
{
  r.read(is);
  return is;
}