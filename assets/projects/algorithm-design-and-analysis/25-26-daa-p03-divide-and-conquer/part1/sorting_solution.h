/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Algorithm Design and Analysis
 * Practice 03: Experimenting with divide and conquer
 * Authors: 
 *   Cristhian Adoney Cruz Delgado
 *   Michelangelo Da Cruz Bochicchio
 * Emails: 
 *   alu0101648293@ull.edu.es
 *   alu0101651217@ull.edu.es
 */

#ifndef SORTING_SOLUTION_H
#define SORTING_SOLUTION_H

#include <vector>

#include "solution.h"

class SortingSolution : public Solution {
 private:
  std::vector<int> data_;

 public:
  SortingSolution(const std::vector<int>& data) : data_(data) {}
  std::vector<int> getData() const { return data_; }
  void Print() const override {
    if (data_.empty()) {
      std::cout << "[]";
      return;
    }

    std::cout << "[" << data_[0];
    for (size_t i = 1; i < data_.size(); ++i) {
      std::cout << ", " << data_[i];
    }
    std::cout << "]" << std::endl;
  }
};

#endif