/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Computability and Algorithmics
 * Year: 2nd
 * Lab 4: regex
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 29/09/2024
 * File scheme.cc: implementation file.
 */

#include "scheme.h"

// Comment implementation
Comment& Comment::operator=(const Comment& other) {
  if (this != &other) {
    begin_line = other.begin_line;
    content = other.content;
  }
  return *this;
}

void Comment::print(std::ostream& os) const {
  os << "[LINE " << begin_line << "] " << content << "\n";
}

Multicomment& Multicomment::operator=(const Multicomment& other) {
  if (this != &other) {
    Comment::operator=(other);
    end_line = other.end_line;
  }
  return *this;
}

void Multicomment::print(std::ostream& os) const {
  os << "[LINE " << begin_line << "-" << end_line << "]\n" << content;
}

// Variable implementation
Variable& Variable::operator=(const Variable& other) {
  if (this != &other) {
    line = other.line;
    name = other.name;
    is_initialized = other.is_initialized;
  }
  return *this;
}

void Variable::print(std::ostream& os) const {}

IntVariable& IntVariable::operator=(const IntVariable& other) {
  if (this != &other) {
    Variable::operator=(other);
    value = other.value;
  }
  return *this;
}

void IntVariable::print(std::ostream& os) const {
  os << "[LINE " << line << "] INT: " << name;
  if (is_initialized) os << " = " << value;
  os << "\n";
}

DoubleVariable& DoubleVariable::operator=(const DoubleVariable& other) {
  if (this != &other) {
    Variable::operator=(other);
    value = other.value;
  }
  return *this;
}

void DoubleVariable::print(std::ostream& os) const {
  os << "[LINE " << line << "] DOUBLE: " << name;
  if (is_initialized) os << " = " << value;
  os << "\n";
}

// Statement implementation
Statement& Statement::operator=(const Statement& other) {
  if (this != &other) {
    line = other.line;
    statement_type = other.statement_type;
  }
  return *this;
}

void Statement::print(std::ostream& os) const {
  os << "[LINE " << line << "] LOOP: ";
  switch (statement_type) {
    case StatementType::is_for:   os << "for\n"; break;
    case StatementType::is_while: os << "while\n"; break;
  }
}

// Default constructor
Scheme::Scheme(const std::string& program_name) : program_name_(program_name) {}

// Destructor
Scheme::~Scheme() {}

// Getters
const std::string& Scheme::get_program_name() const { return program_name_; }
const Multicomment& Scheme::get_program_description() const { return program_description_; }
const std::vector<Variable*>& Scheme::get_program_variables() const { return program_variables_; }
const std::vector<Statement>& Scheme::get_program_statements() const { return program_statements_; }
bool Scheme::get_is_main() const { return is_main_; }
const std::vector<Comment*>& Scheme::get_program_comments() const { return program_comments_; }

// Setters
void Scheme::set_program_name(const std::string& program_name) { 
  program_name_ = program_name;
}
void Scheme::set_program_description(const Multicomment& program_description) { 
  program_description_ = program_description; 
}
void Scheme::set_program_variables(const std::vector<Variable*>& program_variables) { 
  program_variables_ = program_variables; 
}
void Scheme::set_program_statements(const std::vector<Statement>& program_statements) { 
  program_statements_ = program_statements; 
}
void Scheme::set_is_main(bool is_main) { is_main_ = is_main; }
void Scheme::set_program_comments(const std::vector<Comment*>& program_comments) { 
  program_comments_ = program_comments; 
}

// input/output stream operator
std::istream& operator>>(std::istream& is, Scheme& scheme) {
  std::regex regex_int_variable(R"(^\s*int (?!main\b)([_a-zA-Z]\w*)(?: = (\d+))?;\s*$)");
  std::regex regex_double_variable(R"(^\s*double ([_a-zA-Z]\w*)(?: = (\d+\.\d+))?;\s*$)");
  std::regex regex_for_statement(R"(^\s*for \(.*\) \{\s*$)");
  std::regex regex_while_statement(R"(^\s*while \(.*\) \{\s*$)");
  std::regex regex_is_main(R"(^\s*int main\(.*\) \{\s*$)"); 
  std::regex regex_line_comment(R"(^\s*//.*$)");
  std::regex regex_multi_comment(R"(/\*[\s\S]*\*/)");
  std::regex regex_multi_comment_begin(R"(^\s*/\*.*$)");
  std::regex regex_multi_comment_end(R"(^.*\*/\s*$)");

  std::smatch matches;

  Multicomment* description = nullptr;
  bool is_description = false;
  std::vector<Variable*> program_variables;
  std::vector<Statement> program_statements;
  bool is_main = false;
  std::vector<Comment*> program_comments;
  Multicomment* multi_comment = nullptr;
  bool is_multi_comment = false;

  std::ostringstream buffer;
  buffer << is.rdbuf();
  std::string code = buffer.str();

  if (std::regex_search(code, matches, regex_multi_comment)) {
    is_description = true;
    description = new Multicomment();
    description->begin_line = 1;
  }

  is.clear();
  is.seekg(0);
  int line_num = 1;
  std::string line;

  while (std::getline(is, line)) {
    if (is_description) {
      description->content += line + "\n";
      if (std::regex_match(line, regex_multi_comment_end)) {
        description->end_line = line_num;
        program_comments.push_back(description);
        is_description = false;
      }
    } else {
      if (std::regex_match(line, regex_int_variable)) { // int
        std::regex_search(line, matches, regex_int_variable);
        IntVariable* int_variable = new IntVariable();
        int_variable->line = line_num;
        int_variable->name = matches[1].str();
        matches[2].matched ? int_variable->is_initialized = true : int_variable->is_initialized = false;
        if (matches[2].matched) int_variable->value = std::stoi(matches[2]);
        program_variables.push_back(int_variable);
      }
      if (std::regex_match(line, regex_double_variable)) { // double
        std::regex_search(line, matches, regex_double_variable);
        DoubleVariable* double_variable = new DoubleVariable();
        double_variable->line = line_num;
        double_variable->name = matches[1].str();
        matches[2].matched ? double_variable->is_initialized = true : double_variable->is_initialized = false;
        if (matches[2].matched) double_variable->value = std::stod(matches[2]);
        program_variables.push_back(double_variable);      
      }
      if (std::regex_match(line, regex_for_statement)) { // for
        Statement statement;
        statement.line = line_num;
        statement.statement_type = StatementType::is_for;
        program_statements.push_back(statement);
      }
      if (std::regex_match(line, regex_while_statement)) { // while
        Statement statement;
        statement.line = line_num;
        statement.statement_type = StatementType::is_while;
        program_statements.push_back(statement);
      }
      if (std::regex_match(line, regex_is_main)) { // main
        is_main = true;
      }
      if (std::regex_match(line, regex_line_comment)) { // 
        Comment* line_comment = new Comment();
        line_comment->begin_line = line_num;
        line_comment->content = line;
        program_comments.push_back(line_comment);
      }
      if (std::regex_match(line, regex_multi_comment_begin)) { /* */
        is_multi_comment = true;
        multi_comment = new Multicomment();
        multi_comment->begin_line = line_num;
        multi_comment->content += line + "\n";
      } else if (is_multi_comment) {
        multi_comment->content += line + "\n";
        if (std::regex_match(line, regex_multi_comment_end)) {
          multi_comment->end_line = line_num;
          program_comments.push_back(multi_comment);
          is_multi_comment = false;
        }
      }
    }
    line_num++;
  }

  if (description != nullptr) scheme.set_program_description(*description);
  scheme.set_program_variables(program_variables);
  scheme.set_program_statements(program_statements);
  scheme.set_is_main(is_main);
  scheme.set_program_comments(program_comments);

  return is;
}

std::ostream& operator<<(std::ostream& os, const Scheme& scheme) {
  os << "PROGRAM: " << scheme.get_program_name();
  os << "\n";
  os << "DESCRIPTION:\n" << scheme.get_program_description().content;
  os << "\n";

  os << "VARIABLES:\n";
  for (const auto* variable : scheme.get_program_variables()) variable->print(os);
  os << "\n";

  os << "STATEMENTS:\n";
  for (const auto& statement : scheme.get_program_statements()) statement.print(os);
  os << "\n";
  
  os << "MAIN:\n";
  os << (scheme.get_is_main() ? "True\n" : "False\n");
  os << "\n";

  os << "COMMENTS:\n";
  for (const auto* comment : scheme.get_program_comments()) comment->print(os);

  return os;
}