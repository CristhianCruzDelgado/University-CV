// AUTHOR: Cristhian Adoney Cruz Delgado
// DATE: 24/04/24
// EMAIL: alu0101648293@ull.edu.es
// VERSION: 1.0
// SUBJECT: Algorithms and Data Structures
// LAB No.: 6
// COMMENTS: the style guidelines applied from
//              "C++ Programming Style Guidelines" are shown in []
//              https://geosoft.no/development/cppstyle.html

#pragma once 

#include <iostream>
#include "matrix_t.hpp"
#include "vector_t.hpp"
#include "pair_t.h"

#define TRACE(x) cout << (#x) << "= " << (x) << endl

// marks a corridor
#define PASS_ID  0
// marks a wall
#define WALL_ID  1
// marks the exit path
#define PATH_ID  2
// marks the maze entrance
#define START_ID 8
// marks the maze exit
#define END_ID   9

// characters used to print the maze on the screen
#define WALL_CHR  "█"
#define PASS_CHR  " "
#define PATH_CHR  "·"
#define START_CHR "A"
#define END_CHR   "B"

using namespace std;
using namespace ADS;

typedef matrix_t<short> matrix_t_short;
typedef matrix_t<bool> matrix_t_bool;

typedef pair_t<int> pair_ij_t;
typedef vector_t<pair_ij_t> pair_vector_t; 

// enumerates the directions North, East, South and West
enum direction_t {N, E, S, W};

// defines the move vectors in the 4 directions:
//                     N  E  S   W
const short i_d[] = { -1, 0, 1,  0};
const short j_d[] = {  0, 1, 0, -1};

class maze_t 
{
private:
  // matrix that stores the values read from the input
  matrix_t_short matrix_;
  // matrix that stores whether a cell has been visited
  matrix_t_bool visited_;
  // stores the rows and columns of the entrance (start) and exit (end)
  int i_start_, j_start_, i_end_, j_end_;
  // Phase III
  // stores the path
  pair_vector_t path_;

public:
  // constructor and destructor
  maze_t(void);
  ~maze_t();

  // method that solves the maze by calling the other, recursive method
  bool solve(void);

  istream& read(istream& = cin);
  ostream& write(ostream& = cout) const;
  void writePATH() const;
  
private:
  bool is_ok_(const int, const int) const;
  bool solve_(const int, const int);
};

istream& operator>>(istream&, maze_t&);
ostream& operator<<(ostream&, const maze_t&);