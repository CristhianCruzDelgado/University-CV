/** Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 8: grammar to CNF
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 1/11/2024
 * File grammar.h: declaration file.
 * @file grammar.h
 */

#ifndef GRAMMAR_H_
#define GRAMMAR_H_

#include "alphabet.h"
#include "string.h"
#include "symbol.h"

#include <iostream>
#include <map>

/** @class Grammar
 * @brief Class that models a context-free grammar with transformation and access operations.
 *
 * This class allows storing terminal symbols, non-terminal symbols, the initial symbol,
 * and the productions of a grammar. It also provides methods to convert
 * the grammar to Chomsky Normal Form (CNF).
 */
class Grammar {
 public:
  /** @brief Default constructor 
   */
  Grammar();
  /** @brief Copy constructor 
   * @param other Grammar object from which to copy the data.
   * @return Reference to the updated Grammar object.
   */
  Grammar& operator=(const Grammar&);
  /** @brief Destructor 
   */
  ~Grammar();

  /** @brief Gets the set of terminal symbols (alphabet).
   * @return Constant reference to the Alphabet object representing the terminals.
   */
  const Alphabet& get_alphabet() const;
  /** @brief Gets the set of non-terminal symbols.
   * @return Constant reference to the Alphabet object representing the non-terminals.
   */
  const Alphabet& get_no_terminals() const;
  /** @brief Gets the initial non-terminal symbol of the grammar.
   * @return Constant reference to the initial non-terminal Symbol.
   */
  const Symbol& get_initial_no_terminal() const;
  /** @brief Gets the set of productions of the grammar.
   * @return Constant reference to the multimap containing all productions.
   */
  const std::multimap<Symbol, String>& get_productions() const;

  /** @brief Sets the set of terminal symbols (alphabet).
   * @param alphabet Alphabet object representing the terminal symbols.
   */
  void set_alphabet(const Alphabet&);
  /** @brief Sets the set of non-terminal symbols.
   * @param no_terminals Alphabet object representing the non-terminal symbols.
   */
  void set_no_terminals(const Alphabet&);
  /** @brief Sets the initial non-terminal symbol of the grammar.
   * @param inital_no_terminal Symbol object representing the initial non-terminal.
   */
  void set_initial_no_terminal(const Symbol&);
  /** @brief Sets the productions of the grammar.
   * @param productions Multimap containing all grammar productions.
   */
  void set_productions(const std::multimap<Symbol, String>&);

  /** @brief Converts the grammar to its Chomsky Normal Form (CNF).
   * This method transforms the productions so that each one follows the CNF rules:
   * - Productions containing terminals in invalid positions are replaced
   *   by new non-terminals.
   * - Productions longer than two symbols are recursively decomposed.
   * @return Reference to the Grammar object after conversion.
   */
  Grammar& CNF();
  /** @brief Generates a new non-terminal symbol that is not currently in use.
   * @return New non-terminal symbol.
   * @throws std::exception If there are no more available symbols.
   */
  Symbol new_no_terminal() const;

 private:
  Alphabet alphabet_;
  Alphabet no_terminals_; // can not be empty
  Symbol initial_no_terminal_;
  std::multimap<Symbol, String> productions_;
};

/** @brief Overload of the input stream operator to read a grammar from a stream.
 * The input format must include:
 * - Number and list of terminal symbols.
 * - Number and list of non-terminal symbols (the first is considered the initial symbol).
 * - Number of productions followed by the production rules.
 * @param is Input stream.
 * @param grammar Grammar object to be filled.
 * @return Reference to the input stream.
 * @throws BadGrammarInput If the format or data are invalid.
 */
std::istream& operator>>(std::istream&, Grammar&);
/** @brief Overload of the output stream operator to write the grammar in a readable format.
 * Displays:
 * - Σ: alphabet of terminal symbols.
 * - V: set of non-terminal symbols.
 * - S: initial symbol.
 * - P: set of productions.
 * @param os Output stream.
 * @param grammar Grammar object to be printed.
 * @return Reference to the output stream.
 */
std::ostream& operator<<(std::ostream&, const Grammar&);

#endif