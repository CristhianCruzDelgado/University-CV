/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 8: grammar to CNF
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 30/10/2024
 * File alphabet.h: declaration file.
 */

#ifndef ALPHABET_H_
#define ALPHABET_H_

#include "symbol.h"

#include <cctype>
#include <iostream>
#include <set>
#include <string>

/// @brief an alphabet is a non-empty and finite set of symbols
class Alphabet {
 public:
  // Default constructor
  Alphabet();
  // Constructor by set
  Alphabet(const std::set<Symbol>&);
  // Constructor by string
  Alphabet(const std::string&);
  // Copy constructor
  Alphabet(const Alphabet&);
  // Assignment operator
  Alphabet& operator=(const Alphabet&);
  // Destructor
  ~Alphabet();
  // Getter
  const std::set<Symbol>& get_alphabet() const;
  // Setter
  void set_alphabet(const std::set<Symbol>&);

  void insert(Symbol);
  bool is_in(Symbol&) const;

 private:
  std::set<Symbol> alphabet_;
};

// input/output stream operator
std::istream& operator>>(std::istream&, Alphabet&);
std::ostream& operator<<(std::ostream&, const Alphabet&);

#endif