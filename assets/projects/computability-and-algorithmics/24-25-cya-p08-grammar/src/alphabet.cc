/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 8: grammar to CNF
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 30/10/2024
 * File alphabet.cc: implementation file.
 */

#include "alphabet.h"

// Default constructor
Alphabet::Alphabet() : alphabet_() {}

// Constructor by set
Alphabet::Alphabet(const std::set<Symbol>& alphabet) : alphabet_(alphabet) {}

// Constructor by string
Alphabet::Alphabet(const std::string& alphabet) {
  for (const char& symbol : alphabet) {
    if (symbol == '&') throw BadSymbolInput();
    if (isspace(symbol)) continue;
    alphabet_.insert(Symbol(symbol));
  }
}

// Copy constructor
Alphabet::Alphabet(const Alphabet& other) : alphabet_(other.get_alphabet()) {}

// Assignment operator
Alphabet& Alphabet::operator=(const Alphabet& other) {
  if (this != &other) alphabet_ = other.get_alphabet();
  return *this;
}

// Destructor
Alphabet::~Alphabet() {}

// Getter
const std::set<Symbol>& Alphabet::get_alphabet() const { return alphabet_; }

// Setter
void Alphabet::set_alphabet(const std::set<Symbol>& alphabet) { alphabet_ = alphabet; }

void Alphabet::insert(Symbol symbol) { alphabet_.insert(symbol); }

bool Alphabet::is_in(Symbol& symbol) const { return alphabet_.find(symbol) != alphabet_.end(); }

// input/output stream operator
std::istream& operator>>(std::istream& is, Alphabet& my_alphabet) {
  std::string alphabet;
  if (!std::getline(is, alphabet)) return is;
  my_alphabet = Alphabet(alphabet); 
  return is;
}

std::ostream& operator<<(std::ostream& os, const Alphabet& alphabet) {
  os << "{";
  for (auto i = alphabet.get_alphabet().begin(); i != alphabet.get_alphabet().end(); i++) {
    os << *i << (std::next(i) != alphabet.get_alphabet().end() ? ", " : ""); 
  }
  os << "}";
  return os;
}