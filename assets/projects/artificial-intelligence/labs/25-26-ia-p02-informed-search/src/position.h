/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Artificial Intelligence
 * Year: 3rd
 * Lab 2: informed search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 08/10/2025
 * File position.h: declaration file.
 */

#ifndef POSITION_H_
#define POSITION_H_

#include "MyException.h"

#include <iostream>

class Position {
 public:
  // Default constructor
  Position();            
  // Constructor              
  Position(int row, int col); 
  // Destuctor
  ~Position();
  // Assigment operator
  Position& operator=(const Position&);
  // Getters
  const int& get_row() const;
  const int& get_col() const;
  // Setters
  void set_row(const int& row);
  void set_col(const int& col);
  // Comparation operator
  bool operator==(const Position&) const;

 private:
  int row_;
  int col_;
};

// input & output stream operator
std::istream& operator>>(std::istream&, Position&);
std::ostream& operator<<(std::ostream&, const Position&);

#endif
