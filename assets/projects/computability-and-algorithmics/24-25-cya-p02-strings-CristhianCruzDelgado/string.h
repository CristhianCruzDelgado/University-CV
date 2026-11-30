/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 2: strings
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 21/09/2024
 * File string.h: declaration file.
 */

#ifndef STRING_H_
#define STRING_H_

#include "symbol.h"

#include <iostream>
#include <string>
#include <vector>

class Language;

/// @brief a string is a finite sequence of symbols from a given alphabet
class String {
 public:
  // Default constructor
  String();
  // Constructor by string
  String(const std::string&);
  // Constructor by vector
  String(const std::vector<Symbol>&);
  // Copy constructor
  String(const String&);
  // Assignment operator
  String& operator=(const String&);
  // Destructor
  ~String();
  // Getter
  const std::vector<Symbol>& get_string() const;
  // Setter
  void set_string(const std::vector<Symbol>&);
  // Assignment operator
  Symbol& operator[](int);
  const Symbol& operator[](int) const;
  // Comparison operator
  bool operator>(const String&) const;
  bool operator<(const String&) const;
  bool operator==(const String&) const;
  // Length
  int length() const;
  // Reverse
  String reverse() const;
  // Prefixes
  Language prefixes() const;
  Language prefixes(Language, const int) const;
  // Suffixes
  Language sufixes() const;
  Language sufixes(Language, const int) const;

 private:
  std::vector<Symbol> string_;
};

// input/output stream operator
std::istream& operator>>(std::istream&, String&);
std::ostream& operator<<(std::ostream&, const String&);

#endif