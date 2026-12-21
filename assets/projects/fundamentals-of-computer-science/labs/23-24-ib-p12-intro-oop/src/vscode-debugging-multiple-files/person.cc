/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Informática Básica
 *
 * @author F. de Sande
 * @date Dec 13 2021
 * @brief Person class Implementation
 *
 * @see https://www.learncpp.com/cpp-tutorial/89-class-code-and-header-files/
 */

#include <iostream>
#include <string>

#include "person.h"

/*
 * @brief default constructor
 */
Person::Person() : name_{"Alan"}, surname_{"Turing"}, age_{41} {
 std::cout << "DEBUG: DEFAULT Person constructor executed" << std::endl;
}

/*
 * @brief constructor with parameters
 * @param[in] name: string with the first name of the person to create
 * @param[in] surname: string with the surname of the person to create
 * @param[in] age: age of the person to create
 */
Person::Person(const std::string& name, const std::string& surname, const int age) : name_{name}, surname_{surname}, age_{age} {
 std::cout << "DEBUG: Person constructor executed" << std::endl;
}

/*
 * @brief Prints the attributes
 */
void Person::Print() const {
 std::cout << "Name: " << surname() << ", " << name() << ". Age: " << age() << std::endl;
}
