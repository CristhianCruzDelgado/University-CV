/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 4: hash search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 25/3/2025
 * File HashTable.h: header file.
 */

#ifndef HASHTABLE_H_
#define HASHTABLE_H_

#include <vector>

#include "ScatterSearchException.h"
#include "dynamicSequence.h"
#include "staticSequence.h"

template <class Key, class Container>
class HashTable;

template <class K, class C>
std::ostream& operator<<(std::ostream&, const HashTable<K, C>&);

template <class Key, class Container = staticSequence<Key>>
class HashTable : public Sequence<Key> {
 public:
  HashTable(unsigned table_size, DispersionFunction<Key>& df,
            unsigned block_size, ExplorationFunction<Key>& ef)
      : table_(table_size, nullptr),
        table_size_(table_size),
        df_(df),
        block_size_(block_size),
        ef_(ef) {
    if (table_size == 0) {
      throw ScatterSearchZeroSizeVector();
    }
    for (auto& container : table_) {
      container = new Container(block_size);
    }
  }

  bool search(const Key&) const;
  bool insert(const Key&);

  friend std::ostream& operator<< <>(std::ostream&,
                                     const HashTable<Key, Container>&);

  std::ostream& write(std::ostream&) const;

 private:
  std::vector<Container*> table_;
  unsigned table_size_;
  DispersionFunction<Key>& df_;
  unsigned block_size_;
  ExplorationFunction<Key>& ef_;
};

template <class Key>
class HashTable<Key, dynamicSequence<Key>>;

template <class K>
std::ostream& operator<<(std::ostream&,
                         const HashTable<K, dynamicSequence<K>>&);

template <class Key>
class HashTable<Key, dynamicSequence<Key>> : public Sequence<Key> {
 public:
  HashTable(unsigned table_size, DispersionFunction<Key>& df)
      : table_(table_size, dynamicSequence<Key>()),
        table_size_(table_size),
        df_(df) {
    if (table_size == 0) {
      throw ScatterSearchZeroSizeVector();
    }
  }

  bool search(const Key&) const;
  bool insert(const Key&);

  friend std::ostream& operator<< <>(
      std::ostream&, const HashTable<Key, dynamicSequence<Key>>&);

  std::ostream& write(std::ostream&) const;

 private:
  std::vector<dynamicSequence<Key>> table_;
  unsigned table_size_;
  DispersionFunction<Key>& df_;
};

template <class Key, class Container>
bool HashTable<Key, Container>::search(const Key& key) const {
  for (auto& container : table_) {
    if (container->search(key)) {
      return true;
    }
  }
  return false;
}

template <class Key, class Container>
bool HashTable<Key, Container>::insert(const Key& key) {
  if (table_[df_(key)]->insert(key)) {
    return true;
  } else {
    unsigned attempt = 1;
    while (!table_[(df_(key) + ef_(key, attempt)) % table_size_]->insert(key)) {
      attempt++;
      if (attempt > table_size_ * 100) {
        return false;
      }
    }
    return true;
  }
  return false;
}

template <class Key, class Container>
std::ostream& operator<<(std::ostream& os,
                         const HashTable<Key, Container>& hash_table) {
  unsigned pos = 0;
  for (auto& entry : hash_table.table_) {
    os << pos << ": | " << *entry << "|\n";
    pos++;
  }
  return os;
}

template <class Key, class Container>
std::ostream& HashTable<Key, Container>::write(std::ostream& os) const {
  os << *this;
  return os;
}

template <class Key>
bool HashTable<Key, dynamicSequence<Key>>::search(const Key& key) const {
  return table_[df_(key)].search(key);
}

template <class Key>
bool HashTable<Key, dynamicSequence<Key>>::insert(const Key& key) {
  return table_[df_(key)].insert(key);
}

template <class Key>
std::ostream& operator<<(
    std::ostream& os, const HashTable<Key, dynamicSequence<Key>>& hash_table) {
  unsigned pos = 0;
  for (auto& entry : hash_table.table_) {
    os << pos << ": | " << entry << "|\n";
    pos++;
  }
  return os;
}

template <class Key>
std::ostream& HashTable<Key, dynamicSequence<Key>>::write(
    std::ostream& os) const {
  os << *this;
  return os;
}

#endif