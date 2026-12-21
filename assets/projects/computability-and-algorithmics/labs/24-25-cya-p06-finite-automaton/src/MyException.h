/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 6: finite automaton
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 16/10/2024
 * File MyException.h: exception handling file.
 */

#ifndef MYEXCEPTION_H_
#define MYEXCEPTION_H_

#include <exception>
#include <string>
#include <string_view>

class MyException : public std::exception {
 public:
  MyException(std::string_view);
  const char* what() const noexcept override;

 protected:
  std::string exception_;
};

class BadArgs : public MyException {
 public:
  BadArgs();
};

class ShowHelp : public MyException {
 public:
  ShowHelp();
};

class BadSymbolInput : public MyException {
 public:
  BadSymbolInput();
};

class BadFiniteAutomatonInput : public MyException {
 public:
  BadFiniteAutomatonInput();
};

#endif