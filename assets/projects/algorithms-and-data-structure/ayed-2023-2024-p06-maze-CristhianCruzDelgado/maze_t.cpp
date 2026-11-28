// AUTHOR: Cristhian Adoney Cruz Delgado
// DATE: 24/04/24
// EMAIL: alu0101648293@ull.edu.es
// VERSION: 1.0
// SUBJECT: Algorithms and Data Structures
// LAB No.: 6
// COMMENTS: the style guidelines applied from
//              "C++ Programming Style Guidelines" are shown in []
//              https://geosoft.no/development/cppstyle.html

#include "maze_t.hpp"


// constructor
maze_t::maze_t():
matrix_(),
visited_(),
i_start_(-1),
j_start_(-1),
i_end_(-1),
j_end_(-1),
path_()
{}


// destructor
maze_t::~maze_t()
{}



// method that solves the maze by calling the recursive method
bool
maze_t::solve()
{
  return solve_(i_start_, j_start_);
}



// reads the maze as a matrix from the input
istream&
maze_t::read(istream& is)
{ 
  int m, n;
  is >> m >> n;
  assert(m > 0 && n > 0);
  
  matrix_.resize(m, n);
  visited_.resize(m, n);
  path_.resize(m * n);
  
  for (int i = 1; i <= m; i++)
  {
    for (int j = 1; j <= n; j++)
    {
      short s;
      is >> s;
      
      // if the value is a START_ID -> maze entrance
      if (s == START_ID)
      {
        i_start_ = i;
        j_start_ = j;
      }
      // if the value is an END_ID -> maze exit
      else if (s == END_ID)
      {
        i_end_   = i;
        j_end_   = j;
      }
      
      matrix_(i, j) = s;

      pair_ij_t empty_cell;
      empty_cell.set(0, 0);
      int k = 0;
      path_[k] = empty_cell;
      k++;
    }
  }

  // we check that the entrance and the exit were read correctly  
  assert (i_start_ != -1 && j_start_ != -1 && i_end_ != -1 && j_end_ != -1);

  return is;
}



// prints the maze on the screen
ostream&
maze_t::write(ostream& os) const
{
  os << matrix_.get_m() << "x" << matrix_.get_n() << endl;
  for (int i = 1; i <= matrix_.get_m(); i++)
  {
    for (int j = 1; j <= matrix_.get_n(); j++)
      switch (matrix_(i, j))
      { 
        case START_ID: os << START_CHR; break;
        case END_ID:   os << END_CHR;   break;
        case WALL_ID:  os << WALL_CHR;  break;
        case PASS_ID:  os << PASS_CHR;  break;
        case PATH_ID:  os << PATH_CHR;  break;
      }
    os << endl;
  }
  
  return os; 
}

// shows the path using another kind of data structure
void
maze_t::writePATH() const
{
  for (int i = 1; i <= path_.get_size(); i++)
  {
    if ((path_[i - 1].get_i() == 0) && (path_[i - 1].get_j() == 0))
    { 
      cout << PASS_CHR;
    }
    else
    {
      cout << PATH_CHR;
    }
    if ((i % matrix_.get_n()) == 0)
    {
      cout << endl;
    }
  }
}

// PHASE I
// checks that row i and column j are valid before moving to them
bool
maze_t::is_ok_(const int i, const int j) const
{ 
  // return true if ALL of these conditions hold:
  // - row i and column j are within the bounds of the maze,
  // - the cell at (i, j) must not be a wall,
  // - the cell (i, j) must not have been visited before.

  // the matrix is indexed from 1
  if (i < 1 || j < 1) { return false; }
  if (i > matrix_.get_m() || j > matrix_.get_n()) { return false; }
  if (matrix_(i, j) == WALL_ID) { return false; }
  if (visited_(i, j) == true) { return false; }
  return true;
}



// PHASE II and PHASE III
// recursive method that solves the maze
bool
maze_t::solve_(const int i, const int j)
{
  // BASE CASE:
  // return 'true' if 'i' and 'j' have reached the exit

  // [put code here]
  if (matrix_(i, j) == END_ID) { return true; }

  // we mark the cell as visited
  visited_(i, j) = true;
  
  // GENERAL CASE:
  // for each of the 4 possible directions (N, E, S, W), check whether
  // the move is possible (is_ok_) and, if so, try to solve the maze
  // calling 'solve' recursively. 
  // If the call returns 'true', set the cell to PATH_ID, and
  // propagate it by also returning 'true'

  // [put code here]
  direction_t dir;
  pair_ij_t solution;
  for (dir = N; dir <= W; dir = static_cast<direction_t>(dir + 1))
  {
    if (is_ok_(i + i_d[dir], j + j_d[dir]))
    {  
      if (solve_(i + i_d[dir], j + j_d[dir]))
      {
        matrix_(i, j) = PATH_ID;
        solution.set(i, j);
        path_[(i - 1) * matrix_.get_n() + (j - 1)] = solution;
        return true;
      } 
    }
  }

  // we unmark the cell as visited (called "backtracking") and
  // we return 'false'
  visited_(i, j) = false;
  return false;
}

// overloaded input operator
istream&
operator>>(istream& is, maze_t& M)
{
  return M.read(is);
}



// overloaded output operator
ostream&
operator<<(ostream& os, const maze_t& M)
{
  return M.write(os);
}
