// AUTHOR: Cristhian Adoney Cruz Delgado
// DATE: 17/4/24
// EMAIL: alu0101648293@ull.edu.es
// VERSION: 2.0
// SUBJECT: Algorithms and Data Structures
// LAB No.: 5
// STYLE: Google C++ Style Guide
// COMMENTS: Main program to test the expression calculator 
//              in Reverse Polish Notation (RPN)
// BUILD: g++ main_rpn_t.cc -o main_rpn_t
// RUN:
//   ./main_rpn_t < data/data_rpn_t_1.txt
//   ./main_rpn_t < data/data_rpn_t_2.txt
//   ./main_rpn_t < data/data_rpn_t_3.txt
 
// Build with:
// 

#include <iostream>

#include "stack_l_t.h"
#include "queue_l_t.h"
#include "rpn_t.h"

using namespace std;

int main(void) {
  rpn_t<stack_l_t<int>> calculator;
  queue_l_t<char> input_queue;
	
  while (!cin.eof()) 	{
    cin >> ws; // reads the whitespace, which causes problems
    if (!cin.eof()) {
      char c;
      cin >> c;
      input_queue.push(c);
    }
  }

  cout << "Expression to evaluate: ";	
  input_queue.write();

  int r = calculator.evaluate(input_queue);
  cout << "Result: " << r << endl;

  return 0;
}

