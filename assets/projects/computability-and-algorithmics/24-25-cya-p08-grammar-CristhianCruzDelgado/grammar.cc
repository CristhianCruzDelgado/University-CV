/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 8: grammar to CNF
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 1/11/2024
 * File grammar.h: implementation file.
 */

#include "grammar.h"

// Default constructor
Grammar::Grammar() {}

// Copy constructor
Grammar& Grammar::operator=(const Grammar& other) {
  if (this != &other) {
    alphabet_ = other.get_alphabet();
    no_terminals_ = other.get_no_terminals();
    initial_no_terminal_ = other.get_initial_no_terminal();
    productions_ = other.get_productions();
  }
  return *this;
}

// Destructor
Grammar::~Grammar() {}

// Getters
const Alphabet& Grammar::get_alphabet() const { return alphabet_; }
const Alphabet& Grammar::get_no_terminals() const { return no_terminals_; }
const Symbol& Grammar::get_initial_no_terminal() const { return initial_no_terminal_; }
const std::multimap<Symbol, String>& Grammar::get_productions() const { return productions_; }

// Setters
void Grammar::set_alphabet(const Alphabet& alphabet) { alphabet_ = alphabet; }
void Grammar::set_no_terminals(const Alphabet& no_terminals) { no_terminals_ = no_terminals; }
void Grammar::set_initial_no_terminal(const Symbol& inital_no_terminal) { initial_no_terminal_ = inital_no_terminal; } 
void Grammar::set_productions(const std::multimap<Symbol, String>& productions) { productions_ = productions; }

Grammar& Grammar::CNF() { 

  // First step
  // For each production of length bigger than two, if is terminal ...
  std::multimap<Symbol, String> new_productions;
  for (std::pair<const Symbol, String>& production : productions_) {
    if (production.second.length() >= 2) {
      for (int i = 0; i < production.second.length(); i++) {
        if (!alphabet_.is_in(production.second[i])) continue;

        // Check if it is own production has already been created 
        Symbol old_left;
        bool have_production = false;
        for (const std::pair<Symbol, String>& other : new_productions) {
          if (other.second.length() == 1 && other.second[0] == production.second[i]) {
            old_left = other.first;
            have_production = true;
            break;
          }
        }

        // If yes, just replace terminal for no terminal
        if (have_production) {
          production.second[i] = old_left;
        } 
        // If not, replace terminal for new no terminal and create it is own production
        else {
          Symbol new_left = new_no_terminal();
          no_terminals_.insert(new_left);
          productions_.insert({new_left, String(std::vector<Symbol>(1, production.second[i]))});
          new_productions.insert({new_left, String(std::vector<Symbol>(1, production.second[i]))});
          production.second[i] = new_left;
        }
      }
    }
  }

  // Second step
  // For each production of length bigger than three ...
  for (std::pair<const Symbol, String>& production : productions_) {
    if (production.second.length() >= 3) {

      Symbol first = new_no_terminal();
      Symbol current = first;
      no_terminals_.insert(current);

      // Skip first and last no terminal of production
      // Replace the other no terminals for news ones
      for (int i = 1; i < production.second.length() - 2; i++) {
        Symbol next = new_no_terminal();
        no_terminals_.insert(next);
        productions_.insert({current, String(std::vector<Symbol>{production.second[i], next})});
        current = next;
      }

      productions_.insert({current, String(std::vector<Symbol>{production.second[production.second.length() - 2], production.second[production.second.length() - 1]})});
      production.second = String(std::vector<Symbol>{production.second[0], first});
    }
  }
  
  return *this;
}

Symbol Grammar::new_no_terminal() const {
  for (Symbol no_terminal = 'A'; no_terminal < 'Z'; ++no_terminal) 
    if (!no_terminals_.is_in(no_terminal)) return no_terminal;
  throw std::exception();
}

// input/output stream operator
std::istream& operator>>(std::istream& is, Grammar& grammar) { 
  // Alphabet lines
  Alphabet alphabet;
  int n_terminals;
  is >> n_terminals;
  if (is.fail() || n_terminals < 0) throw BadGrammarInput();
  Symbol terminal;
  for (int i = 0; i < n_terminals; i++) {
    is >> terminal;
    if (is.fail()) throw BadGrammarInput();
    alphabet.insert(terminal);
  }
  grammar.set_alphabet(alphabet);

  // No terminals lines
  Alphabet no_terminals;
  int n_no_terminals;
  is >> n_no_terminals;
  if (is.fail() || n_no_terminals < 1) throw BadGrammarInput();
  Symbol no_terminal;
  for (int i = 0; i < n_no_terminals; i++) {
    is >> no_terminal;
    if (is.fail() || alphabet.is_in(no_terminal)) throw BadGrammarInput();
    if (i == 0) grammar.set_initial_no_terminal(no_terminal);
    no_terminals.insert(no_terminal);
  }
  grammar.set_no_terminals(no_terminals);

  // Productions lines
  std::multimap<Symbol, String> productions;
  int n_productions;
  is >> n_productions;
  if (is.fail() || n_productions < 0) throw BadGrammarInput();
  Symbol left;
  String right;
  for (int i = 0; i < n_productions; i++) {
    is >> left >> right;
    if (is.fail() || !no_terminals.is_in(left)) throw BadGrammarInput();
    for (int j = 0; j < right.length(); j++) if (!alphabet.is_in(right[j]) && !no_terminals.is_in(right[j])) throw BadGrammarInput();
    productions.insert({left, right});
  }
  grammar.set_productions(productions);

  return is; 
}

std::ostream& operator<<(std::ostream& os, const Grammar& grammar) { 
  os << "Σ: " << grammar.get_alphabet() << "\n";
  os << "V: " << grammar.get_no_terminals() << "\n";
  os << "S: " << grammar.get_initial_no_terminal() << "\n";
  os << "P:";
  Symbol current {};
  for (const std::pair<Symbol, String>& production : grammar.get_productions()) {
    if (!(production.first == current)) {
      os << "\n" << production.first << " -> " << production.second;
      current = production.first;
    } else os << "|" << production.second;
  }
  os << "\n";
  return os; 
}