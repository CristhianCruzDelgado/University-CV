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

  // computes the sum of two consecutive elements of a vector
  void sum_consecut(const int);

  //PHASE II: scalar product
  T scal_prod(const T, const T);
  double scal_prod(const vector_t<rational_t>& v, const vector_t<rational_t>& w);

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


// PHASE II: scalar product
/*
template<class T>
T
scal_prod(const vector_t<T>& v, const vector_t<T>& w)
{
  if (v.sz_ == w.sz_) 
  {
    int product;
    for (int i = 0; i < v.sz_; ++i) 
    {
      product = product + v.v_[i] * w.v_[i];
    }
  }
}



template<class T>
double
scal_prod(const vector_t<rational_t>& v, const vector_t<rational_t>& w)
{
  if (v.sz_ == w.sz_) 
  {
    double product;
    for (int i = 0; i < v.sz_; ++i) 
    {
      product = product + v.at(i).get_val() * w.at(i).get_val();
    }
  }
}
*/

// Adds consecutive elements
template<class T>
T
sum_consecut(const vector_t<int>& n)
{
  for (int i = 0; i < (n.sz_ - 1); ++i)
  {
    n.v_[i] = n.v_[i] + n.v_[i + 1];
  }
}