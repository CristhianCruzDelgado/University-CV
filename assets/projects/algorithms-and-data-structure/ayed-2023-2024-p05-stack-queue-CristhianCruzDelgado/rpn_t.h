// AUTHOR: Cristhian Adoney Cruz Delgado
// DATE: 17/4/24
// EMAIL: alu0101648293@ull.edu.es 
// VERSION: 2.0
// SUBJECT: Algorithms and Data Structures
// LAB No.: 5
// STYLE: Google C++ Style Guide
// COMMENTS: RPN (Reverse Polish Notation) class
 
#ifndef RPNT_H_
#define RPNT_H_

#include <iostream>
#include <cctype>
#include <cmath>
//#include <cstdlib>

#include "queue_l_t.h"

// RPN (Reverse Polish Notation) class
template <class T> class rpn_t {
 public:
  // constructor
 rpn_t(void) : stack_(), queue_() {}

  // destructor
  ~rpn_t() {}

  // operations
  const int evaluate(queue_l_t<char>&);

 private: 
  T stack_;
  T queue_; // modification
  void operate_(const char op);
};


// operations
template<class T> const int rpn_t<T>::evaluate(queue_l_t<char>& q) {
  queue_l_t<char> operators; // modification
  while (!q.empty()) 	{
    char c = q.front();
    
    q.pop();
    std::cout << "We take a character from the queue: " << c;

    if (isdigit(c)) {
      int i = c - '0';
      stack_.push(i);
      std::cout << " (it is a digit) " << std::endl 
                << "   We push it onto the stack..." << std::endl;
    } else {
      std::cout << " (it is an operator)" << std::endl;
      operators.push(c); // modification
      operate_(c);
    }
  }

  operators.write(); // modification

  int r = stack_.top();
  return r;
}

template<class T> void rpn_t<T>::operate_(const char c) {
  assert(c == '+' || c == '-' || c == '*' || c == '/' || c == '^' || c == 'r' || c == 'l' || c == 'c');
  int OPa, OPb, result;
  OPa = stack_.top();
  stack_.pop();
  std::cout << "   We pop an operand from the stack: " << OPa << std::endl;
  if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
    OPb = stack_.top();
    stack_.pop();
    std::cout << "   We pop another operand from the stack: " << OPb << std::endl;
  }
  switch (c) {
    case '+':
      result = OPa + OPb;
      break;
    case '-':
      result = OPb - OPa;
      break;
    case '*':
      result = OPa * OPb;
      break;
    case '/':
      result = OPb / OPa;
      break;
    case '^':
      result = pow(OPb, OPa);
      break;
    case 'r':
      result = sqrt(OPa);
      break;
    case 'l':
      result = log2(OPa);
      break;
    case 'c':
      result = pow(OPa, 2); 
      break;
  }

  stack_.push(result);
  std::cout << "   We push the result onto the stack: " << result << std::endl;
}

 
#endif  // RPNT_H_
