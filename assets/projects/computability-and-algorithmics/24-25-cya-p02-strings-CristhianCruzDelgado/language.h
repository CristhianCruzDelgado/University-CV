/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 2: strings
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 21/09/2024
 * File language.h: declaration file.
 */

#ifndef LANGUAGE_H_
#define LANGUAGE_H_

#include "string.h"

#include <iostream>
#include <set>

/// @brief a language is a set of strings
///        a language can be empty, it can contain a finite number of strings, or it can be infinite.
class Language {
 public:
  // Default constructor
  Language();
  // Constructor 
  Language(const std::set<String>&);
  // Copy constructor
  Language(const Language&);
  // Assignment operator
  Language& operator=(const Language&);
  // Destructor
  ~Language();
  // Getter
  const std::set<String>& get_language() const;
  // Setter
  void set_language(const std::set<String>&);
  // Insert
  void insert(const String&);

 private:
  std::set<String> language_;
};

// input/output stream operator
std::istream& operator>>(std::istream&, Language&);
std::ostream& operator<<(std::ostream&, const Language&);

#endif