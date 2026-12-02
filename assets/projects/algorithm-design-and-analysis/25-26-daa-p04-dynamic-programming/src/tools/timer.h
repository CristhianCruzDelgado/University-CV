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

#ifndef TIMER_H_
#define TIMER_H_

#include <chrono>

class Timer {
 public:
  void begin();
  void end();
  double elapsed() const;

 private:
  std::chrono::high_resolution_clock::time_point begin_time_;
  std::chrono::high_resolution_clock::time_point end_time_;
};

#endif