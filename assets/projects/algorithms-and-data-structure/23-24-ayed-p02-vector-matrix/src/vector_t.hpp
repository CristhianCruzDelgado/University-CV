// AUTHOR: Cristhian Adoney Cruz Delgado
// DATE: 28/02/24
// EMAIL: alu0101648293@ull.edu.es
// VERSION: 1.0
// SUBJECT: Algorithms and Data Structures
// LAB No.: 2
// COMMENTS: the style guidelines applied from
//              "C++ Programming Style Guidelines" are shown in []
//              https://geosoft.no/development/cppstyle.html

#pragma once

#include <iostream>
#include <cassert>

#include "rational_t.hpp"

using namespace std;

template<class T>
class vector_t
{
public:
  // constructor and destructor
  vector_t(const int = 0);
  ~vector_t();
  
  // changes the size of the vector
  void resize(const int);
  
  // getters
  T get_val(const int) const;  // of the value
  int get_size(void) const;  // of the size
  
  // setters
  void set_val(const int, const T);
  
  // getters-setters
  T& at(const int);
  T& operator[](const int);
  
  // const getters
  const T& at(const int) const;
  const T& operator[](const int) const;

  // I/O
  void write(ostream& = cout) const;
  void read(istream& = cin);

private:
  T *v_;
  int sz_;
  
  void build(void);
  void destroy(void);
};


// calls the constructor so a pointer allocates memory for the vector
template<class T>
vector_t<T>::vector_t(const int n)
{ sz_ = n;
  build();
}


// calls the destructor so a pointer deletes the vector 
// and frees the memory
template<class T>
vector_t<T>::~vector_t()
{
  destroy();
}


// constructor
template<class T>
void
vector_t<T>::build()
{
  v_ = NULL;
  if (sz_ != 0) {
    v_ = new T[sz_];
    assert(v_ != NULL);
  }
}


// destructor
template<class T>
void
vector_t<T>::destroy()
{
  if (v_ != NULL) {
    delete[] v_;
    v_ = NULL;
  }
  sz_ = 0;
}


// calls a constructor for a new size
template<class T>
void
vector_t<T>::resize(const int n)
{
  destroy();
  sz_ = n;
  build();
}


// computes the value of i
template<class T>
inline T
vector_t<T>::get_val(const int i) const
{
  assert(i >= 0 && i < get_size());
  return v_[i];
}


// computes the size of the vector
template<class T>
inline int
vector_t<T>::get_size() const
{
  return sz_;
}


// sets the value at a position
template<class T>
void
vector_t<T>::set_val(const int i, const T d)
{
  assert(i >= 0 && i < get_size());
  v_[i] = d;
}


// getter of i
template<class T>
T&
vector_t<T>::at(const int i)
{
  assert(i >= 0 && i < get_size());
  return v_[i];
}


// [] overload
template<class T>
T&
vector_t<T>::operator[](const int i)
{
  return at(i);
}


// getter of i, const
template<class T>
const T&
vector_t<T>::at(const int i) const
{
  assert(i >= 0 && i < get_size());
  return v_[i];
}


// [] overload, const
template<class T>
const T&
vector_t<T>::operator[](const int i) const
{
  return at(i);
}


// screen output
// output overload
template<class T>
void
vector_t<T>::write(ostream& os) const
{ 
  os << get_size() << ":\t";
  for (int i = 0; i < get_size(); i++)
    os << at(i) << "\t";
  os << endl;
}


// screen input
// input overload
template<class T>
void
vector_t<T>::read(istream& is)
{
  is >> sz_;
  resize(sz_);
  for (int i = 0; i < sz_; ++i)
    is >> at(i);
}


// PHASE II: scalar product of two vectors of the same size
template<class T>
T
scal_prod(const vector_t<T>& v, const vector_t<T>& w)
{
  assert(v.get_size() == w.get_size());
  T product = T();
  for (int i = 0; i < v.get_size(); ++i)
    product = product + v[i] * w[i];
  return product;
}


// PHASE II: scalar product of two vectors of rationals, as a real number
inline double
scal_prod(const vector_t<rational_t>& v, const vector_t<rational_t>& w)
{
  assert(v.get_size() == w.get_size());
  double product = 0.0;
  for (int i = 0; i < v.get_size(); ++i)
    product = product + v[i].value() * w[i].value();
  return product;
}
