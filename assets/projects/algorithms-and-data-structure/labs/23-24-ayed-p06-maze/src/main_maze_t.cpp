// AUTHOR: Cristhian Adoney Cruz Delgado
// DATE: 24/04/24
// EMAIL: alu0101648293@ull.edu.es
// VERSION: 1.0
// SUBJECT: Algorithms and Data Structures
// LAB No.: 6
// COMMENTS: the style guidelines applied from
//              "C++ Programming Style Guidelines" are shown in []
//              https://geosoft.no/development/cppstyle.html
// Build with:
// g++ main_maze_t.cpp maze_t.cpp -o main_maze_t

#include <iostream>
#include "maze_t.hpp"

using namespace std;

int main()
{ 
  maze_t M;
  
  cin >> M;
  
  cout << M << endl;
  
  if (M.solve())
  { 
    cout << "A way out of the maze has been found!" << endl;
    cout << M << endl;
    // Phase III
    // M.writePATH();
  }
  else
    cout << "No way out of the maze could be found..." << endl;
  
  return 0;
}