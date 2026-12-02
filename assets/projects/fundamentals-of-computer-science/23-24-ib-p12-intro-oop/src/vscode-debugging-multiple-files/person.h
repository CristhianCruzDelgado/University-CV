/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Informática Básica
 *
 * @author F. de Sande
 * @date Dec 13 2021
 * @brief Person class Definition
 *
 * @see https://www.learncpp.com/cpp-tutorial/header-guards/
 */

#ifndef PERSON_H
#define PERSON_H

#include <string>

/**
 * Person class.
 *       Represents a person by their first name, surname and age
 */
class Person {
 public:
  Person();
  Person(const std::string& name, const std::string& surname, const int age);
  std::string name() const { return name_; }
  std::string surname() const { return surname_; }
  int age() const { return age_; }
  void Print() const;
 private:
  std::string name_{""};     /** First name of the person */
  std::string surname_{""};   /** Surname of the person */
  int age_{0};                /** Age of the person */
};

#endif
