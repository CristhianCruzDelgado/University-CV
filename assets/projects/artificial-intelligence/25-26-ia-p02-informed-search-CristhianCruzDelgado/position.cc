/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Artificial Intelligence
 * Year: 3rd
 * Lab 2: informed search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 08/10/2025
 * File position.cc: implementation file.
 */

#include "position.h"

// Default constructor
Position::Position() : row_(0), col_(0) {}

// Constructor
Position::Position(int row, int col) : row_(row), col_(col) {
  if (row < 0 || col < 0) throw std::exception();
}

// Destructor
Position::~Position() {}

// Assigment operator
Position& Position::operator=(const Position& other) {
  if (this != &other) {
    row_ = other.row_;
    col_ = other.col_;
  }
  return *this;
}

// Getters
const int& Position::get_row() const { return row_; }
const int& Position::get_col() const { return col_; }

// Setters
void Position::set_row(const int& row) { row_ = row; }
void Position::set_col(const int& col) { col_ = col; }

// Comparation operator
bool Position::operator==(const Position& position) const {
  return ((this->row_ == position.get_row()) && (this->col_ == position.get_col()));
}

// input & output stream operator
std::istream& operator>>(std::istream& is, Position& position) { 
  int row, col;
  is >> row >> col;
  position.set_row(row);
  position.set_col(col);
  return is;
}

std::ostream& operator<<(std::ostream& os, const Position& position) {
  os << "(" << position.get_row() + 1 << ", " << position.get_col() + 1 << ")";
  return os;
}