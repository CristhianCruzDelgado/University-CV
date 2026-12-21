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

#ifndef TABLE_H_
#define TABLE_H_

#include "../instances/instance.h"
#include "../instances/employees-days-shifts.h"
#include "../solutions/solution.h"
#include "../solutions/schedule.h"

#include <iomanip>
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

class Table {
 public:
  Table(Instance*, Solution*, double);

  void printSchedule(const std::string&) const;
  void printSummary() const;

 private:
  std::vector<std::string> employeeNames_;
  int days_;
  std::vector<std::string> shiftNames_;
  double objectiveValue_;
  double elapsedMs_;
  
  // schedule_[e][d][s]
  std::vector<std::vector<std::vector<bool>>> schedule_;
};

#endif