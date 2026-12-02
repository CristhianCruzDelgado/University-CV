/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 8: grammar to CNF
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 30/10/2024
 * File symbol.h: declaration file.
 */

#ifndef SYMBOL_H_
#define SYMBOL_H_

#include "MyException.h"

#include <cctype>
#include <iostream>

class Symbol {
 public:
  // Default constructor
  Symbol();
  // Constructor
  Symbol(const char&);
  // Copy constructor
  Symbol(const Symbol&);
  // Assignment operator
  Symbol& operator=(const Symbol&);
  // Destructor
  ~Symbol();
  // Getter
  const char& get_symbol() const;
  // Setter
  void set_symbol(const char&);
  // Comparison operator
  bool operator>(const Symbol&) const;
  bool operator<(const Symbol&) const;
  bool operator==(const Symbol&) const;
  // Increment operator
  Symbol& operator++();

 private:
  char symbol_;
};

// input/output stream operator
std::istream& operator>>(std::istream&, Symbol&);
std::ostream& operator<<(std::ostream&, const Symbol&);

#endif