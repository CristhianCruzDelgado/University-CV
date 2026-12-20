/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 02: Turing Machine
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef MOVEMENT_H_
#define MOVEMENT_H_

#include <ostream>

// Movements of the head: left, right or no movement.
enum class Movement { kLeft, kRight, kStay };

// Converts L, R or S. Throws std::invalid_argument for any other character.
Movement parseMovement(char character);

std::ostream& operator<<(std::ostream&, Movement);

#endif
