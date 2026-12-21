/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Algorithm Design and Analysis
 * Curso: 3º
 * Practice 01: Algorithm analysis
 * Autor: Cristhian Adoney Cruz Delgado
 * Correo: alu0101648293@ull.edu.es
 * Fecha: 03/02/2026
 */

#ifndef MY_EXCEPTION_H_
#define MY_EXCEPTION_H_

#include <exception>

constexpr const char* BAD_ARGS_MESSAGE = 
  "\nerror: BadArgs\ntry: ./AlgorithmAnalysis --help\n";
constexpr const char* BAD_INDEX_MESSAGE =
  "\nerror: BadIndex\ntry: Matrix range (0 .. m1 - 1, 0 .. n1 - 1)\n";
constexpr const char* BAD_RANGE_MESSAGE = 
  "\nerror: BadRange\ntry: Matrix range (m1 >= 0, n1 >= 0)\n";
constexpr const char* BAD_SIZE_MESSAGE =
  "\nerror: BadSize\ntry: n1 = m2\n";
constexpr const char* SHOW_HELP_MESSAGE = 
  "\nhelp: This program analize the result of the algorithms "
  "that calculate the multiplication of matrix 1 and matrix 2 "
  "by iterating rows and by iterating cols.\n"
  "try: ./AlgorithmAnalysis - Executable.\n"
  "INT: m1 - Number of rows of matrix 1.\n"
  "INT: n1 - Number of cols of matrix 1.\n"
  "INT: m2 - Number of rows of matrix 2.\n"
  "INT: n2 - Number of cols of matrix 2.\n"
  "INT: it - Number of analysis iterations.\n"
  "All INT must be < 9999!\n";

class MyException : public std::exception {
 public:
  MyException(const char*);
  const char* what() const noexcept override;

 protected:
  const char* exception_;
};

class BadArgs : public MyException {
 public:
  BadArgs();
};

class BadIndex : public MyException {
 public:
  BadIndex();
};

class BadRange : public MyException {
 public:
  BadRange();
};

class BadSize : public MyException {
 public:
  BadSize();
};

class ShowHelp : public MyException {
 public:
  ShowHelp();
};

#endif
