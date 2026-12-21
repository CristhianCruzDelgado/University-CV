/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 4: regex
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 29/09/2024
 * File scheme.h: declaration file.
 */

#ifndef SCHEME_H_
#define SCHEME_H_

#include <fstream>
#include <iostream>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

struct Comment {
  unsigned begin_line;
  std::string content;

  Comment& operator=(const Comment& other);
  virtual void print(std::ostream& os) const;
};

struct Multicomment : Comment {
  unsigned end_line;

  Multicomment& operator=(const Multicomment& other);
  void print(std::ostream& os) const override;
};

struct Variable {
  unsigned line;
  std::string name;
  bool is_initialized;

  Variable& operator=(const Variable& other);
  virtual void print(std::ostream& os) const;
};

struct IntVariable : Variable {
  int value;

  IntVariable& operator=(const IntVariable& other);
  void print(std::ostream& os) const override;
};

struct DoubleVariable : Variable {
  double value;

  DoubleVariable& operator=(const DoubleVariable& other);
  void print(std::ostream& os) const override;
};

enum class StatementType { is_for, is_while };

struct Statement {
  unsigned line;
  StatementType statement_type;

  Statement& operator=(const Statement& other);
  void print(std::ostream& os) const;
};

class Scheme {
 public:
  // Default constructor
  Scheme(const std::string&);
  // Destructor
  ~Scheme();
  // Getters
  const std::string& get_program_name() const;
  const Multicomment& get_program_description() const;
  const std::vector<Variable*>& get_program_variables() const;
  const std::vector<Statement>& get_program_statements() const;
  bool get_is_main() const;
  const std::vector<Comment*>& get_program_comments() const;
  // Setters
  void set_program_name(const std::string&);
  void set_program_description(const Multicomment&);
  void set_program_variables(const std::vector<Variable*>&);
  void set_program_statements(const std::vector<Statement>&);
  void set_is_main(bool is_main);
  void set_program_comments(const std::vector<Comment*>&);

 private:
  std::string program_name_;
  Multicomment program_description_;
  std::vector<Variable*> program_variables_;
  std::vector<Statement> program_statements_;
  bool is_main_;
  std::vector<Comment*> program_comments_;
};

// input/output stream operator
std::istream& operator>>(std::istream&, Scheme&);
std::ostream& operator<<(std::ostream&, const Scheme&);

#endif