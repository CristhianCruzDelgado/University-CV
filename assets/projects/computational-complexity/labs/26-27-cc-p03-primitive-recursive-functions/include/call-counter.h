/**
 * Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Computational Complexity
 * Practice 03: Primitive Recursive Functions
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 */

#ifndef CALL_COUNTER_H_
#define CALL_COUNTER_H_

// Counts the calls of one evaluation. It travels with the evaluation, so the
// functions stay immutable and two evaluations never share a count.
class CallCounter {
 public:
  void recordCall() { ++calls_; }
  unsigned long getCalls() const { return calls_; }

 private:
  unsigned long calls_ = 0;
};

#endif
