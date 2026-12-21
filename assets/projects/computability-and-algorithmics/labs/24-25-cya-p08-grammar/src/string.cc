/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 8: grammar to CNF
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 30/10/2024
 * File string.cc: implementation file.
 */

#include "string.h"

// Default constructor
String::String() : string_() {}

// Constructor by string
String::String(const std::string& string) {
  if (string == "&") String();
  else {
    for (const char& symbol : string) {
      if (symbol == '&') throw BadSymbolInput();
      if (symbol == ' ') continue;
      string_.push_back(Symbol(symbol));
    }
  }
}

// Constructor by vector
String::String(const std::vector<Symbol>& string) : string_(string) {}

// Copy constructor
String::String(const String& other) : string_(other.get_string()) {}

// Assignment operator
String& String::operator=(const String& other) {
  if (this != &other) string_ = other.get_string();
  return *this;
}

// Destructor
String::~String() {}

// Getter
const std::vector<Symbol>& String::get_string() const { return string_; }

// Setter
void String::set_string(const std::vector<Symbol>& string) { string_ = string; }

// Assignment operator
Symbol& String::operator[](int index) { return string_[index]; }
const Symbol& String::operator[](int index) const { return string_[index]; }

// Comparison operator
bool String::operator>(const String& string) const { 
  return (this->length() > string.length());
}
bool String::operator<(const String& string) const { 
  return (this->length() < string.length());
}
bool String::operator==(const String& string) const { 
  return (this->length() == string.length());
}

// Length
int String::length() const { return string_.size(); }

// Reverse
String String::reverse() const {
  std::vector<Symbol> reverse;
  for (int i = this->length() - 1; i >= 0; i--) {
    reverse.push_back(string_[i]);
  }
  return String(reverse);
}

// input/output stream operator
std::istream& operator>>(std::istream& is, String& my_string) {
  std::string string;
  if (!std::getline(is, string)) return is;
  my_string = String(string);
  return is;
}

std::ostream& operator<<(std::ostream& os, const String& string) {
  if (string.length() == 0) os << "&";
  for (int i = 0; i < string.length(); i++) {
    os << string.get_string()[i]; 
  }
  return os;
}