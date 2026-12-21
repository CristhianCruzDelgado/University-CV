/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 2: strings
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 21/09/2024
 * File language.cc: implementation file.
 */

#include "language.h"

// Default constructor
Language::Language() : language_() {}

// Constructor 
Language::Language(const std::set<String>& language) : language_(language) {}

// Copy constructor
Language::Language(const Language& other) : language_(other.get_language()) {}


// Assignment operator
Language& Language::operator=(const Language& other) {
  if (this != &other) language_ = other.get_language();
  return *this;
}

// Destructor
Language::~Language() {}

// Getter
const std::set<String>& Language::get_language() const { return language_; }

// Setter
void Language::set_language(const std::set<String>& language) { language_ = language; }

// Insert
void Language::insert(const String& string) { language_.insert(string); }

// input/output stream operator
std::istream& operator>>(std::istream& is, Language& my_language) {
  // to do
  return is;
}

std::ostream& operator<<(std::ostream& os, const Language& language) {
  os << "{";
  for (auto i = language.get_language().begin(); i != language.get_language().end(); i++) {
    os << *i << (std::next(i) != language.get_language().end() ? ", " : ""); 
  }
  os << "}";
  return os;
}