/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 8: grammar to CNF
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 30/10/2024
 * File symbol.cc: implementation file.
 */

#include "symbol.h"

// Default constructor
Symbol::Symbol() : symbol_() {}

// Constructor
Symbol::Symbol(const char& symbol) : symbol_(symbol) {}

// Copy constructor
Symbol::Symbol(const Symbol& other) : symbol_(other.get_symbol()) {}

// Assignment operator
Symbol& Symbol::operator=(const Symbol& other) { 
  if (this != &other) symbol_ = other.get_symbol();
  return *this;
}

// Destructor
Symbol::~Symbol() {}

// Getter
const char& Symbol::get_symbol() const { return symbol_; }

// Setter
void Symbol::set_symbol(const char& symbol) { symbol_ = symbol; }

// Comparison operator
bool Symbol::operator>(const Symbol& other) const { 
  return (symbol_ > other.get_symbol());
}
bool Symbol::operator<(const Symbol& other) const {
  return (symbol_ < other.get_symbol());
}
bool Symbol::operator==(const Symbol& other) const {
  return (symbol_ == other.get_symbol());
}

// Increment operator
Symbol& Symbol::operator++() { 
  symbol_++;
  return *this; 
}

// input/output stream operator
std::istream& operator>>(std::istream& is, Symbol& my_symbol) {
  char symbol;
  if (is >> symbol) my_symbol.set_symbol(symbol);
  return is;
}

std::ostream& operator<<(std::ostream& os, const Symbol& symbol) {
  os << symbol.get_symbol();
  return os;
}