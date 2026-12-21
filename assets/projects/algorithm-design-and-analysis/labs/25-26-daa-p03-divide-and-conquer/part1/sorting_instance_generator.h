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

#ifndef SORTING_INSTANCE_GENERATOR_H
#define SORTING_INSTANCE_GENERATOR_H

#include "sorting_instance.h"

class SortingInstanceGenerator {
 public:
  static SortingInstance Generate(int size, int max_value = 100);
};

#endif