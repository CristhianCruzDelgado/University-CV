/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 4: hash search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 25/3/2025
 * File Sequence.h: header file.
 */

#ifndef SEQUENCE_H_
#define SEQUENCE_H_

#include <iostream>

template <class Key>
class Sequence;

template <class K>
std::ostream& operator<<(std::ostream&, const Sequence<K>&);

template <class Key>
class Sequence {
 public:
  virtual bool search(const Key& k) const = 0;
  virtual bool insert(const Key& k) = 0;

  friend std::ostream& operator<< <>(std::ostream&, const Sequence<Key>&);

  virtual std::ostream& write(std::ostream&) const = 0;
};

template <class Key>
std::ostream& operator<<(std::ostream& os, const Sequence<Key>& sequence) {
  return sequence.write(os);
}

#endif
