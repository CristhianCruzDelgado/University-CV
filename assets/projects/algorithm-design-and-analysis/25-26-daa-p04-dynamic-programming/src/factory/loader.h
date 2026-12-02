/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Algorithm Design and Analysis
 * Practice 03|04: Employee scheduling
 * Authors: 
 *   Cristhian Adoney Cruz Delgado
 *   Michelangelo Da Cruz Bochicchio
 * Emails: 
 *   alu0101648293@ull.edu.es
 *   alu0101651217@ull.edu.es
 */

#ifndef LOADER_H_
#define LOADER_H_

#include <string>

class Instance;
class Algorithm;

template<typename T>
class Loader {
 public:
  virtual ~Loader() = default;
  virtual T* load(const std::string&) const = 0;
};

#endif