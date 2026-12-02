/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Algorithm Design and Analysis
 * Curso: 3º
 * Practice 01: Algorithm analysis
 * Autor: Cristhian Adoney Cruz Delgado
 * Correo: alu0101648293@ull.edu.es
 * Fecha: 03/02/2026
 */

#include "my_exception.h"

// Constructor
MyException::MyException(const char* e) : exception_(e) {}

const char* MyException::what() const noexcept { return exception_; }

// Consturctor
BadArgs::BadArgs() : MyException(BAD_ARGS_MESSAGE) {}

// Consturctor
BadIndex::BadIndex() : MyException(BAD_INDEX_MESSAGE) {}

// Consturctor
BadRange::BadRange() : MyException(BAD_RANGE_MESSAGE) {}

// Consturctor
BadSize::BadSize() : MyException(BAD_SIZE_MESSAGE) {}

// Constructor
ShowHelp::ShowHelp() : MyException(SHOW_HELP_MESSAGE) {}
