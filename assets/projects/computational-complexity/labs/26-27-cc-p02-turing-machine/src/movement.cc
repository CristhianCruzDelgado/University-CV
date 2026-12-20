/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 02: Turing Machine
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#include "movement.h"

#include <stdexcept>
#include <string>

Movement parseMovement(char character) {
  switch (character) {
    case 'L': return Movement::kLeft;
    case 'R': return Movement::kRight;
    case 'S': return Movement::kStay;
    default:
      throw std::invalid_argument(std::string("Invalid movement: ") +
                                  character);
  }
}

std::ostream& operator<<(std::ostream& os, Movement movement) {
  switch (movement) {
    case Movement::kLeft: return os << 'L';
    case Movement::kRight: return os << 'R';
    case Movement::kStay: return os << 'S';
  }
  return os;
}
