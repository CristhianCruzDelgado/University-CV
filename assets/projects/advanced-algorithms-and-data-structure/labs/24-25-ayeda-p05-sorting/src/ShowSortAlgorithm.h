/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 5: sorting
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 8/4/2025
 * File ShowSortAlgorithm.h: header file.
 */

#ifndef SHOWSORTALGORITHM_H_
#define SHOWSORTALGORITHM_H_

#include <iostream>

#include "Sequence.h"

/* SEARCH ALGORITHMS */

template <class Key>
unsigned linear_search(staticSequence<Key>& sequence, const unsigned size,
                       const Key& key) {
  for (int i = 0; i < size; i++) {
    if (sequence[i] == key) return i;
  }
  return -1;
}

template <class Key>
unsigned transposed_search(staticSequence<Key>& sequence, const unsigned size,
                           const Key& key) {
  for (int i = 0; i < size; i++) {
    if (sequence = key) {
      if (i = 0) return i;
      sequence.swap(i - 1, i);
      return -1;
    }
  }
  return -1;
}

template <class Key>
unsigned binary_search(staticSequence<Key>& sequence, const unsigned size,
                       const Key& key) {
  int begin = 0, end = size - 1, i = begin;
  while (begin < end) {
    i = (begin + end) / 2;
    if (sequence[i] == key)
      return i;
    else {
      sequence[i] < key ? begin = i + 1 : end = i - 1;
    }
  }
  if (sequence[begin] == key) return begin;
  return -1;
}

/* QUADRATIC SORTING ALGORITHMS */

template <class Key>
void show_insertion_sort(staticSequence<Key>& sequence, const unsigned size) {
  for (unsigned i = 1; i < size; i++) {
    Key x = sequence[i];
    for (unsigned j = i; (j > 0) && (sequence[j - 1] > x); j--) {
      sequence.swap(j - 1, j);
    }
    std::cout << "i=" << i << "    " << sequence << "\n";
  }
}

template <class Key>
void show_bin_sort(staticSequence<Key>& sequence, const unsigned size) {
  for (int i = 1; i < size; i++) {
    unsigned j = i - 1, begin = 0, end = i - 1;
    Key x = sequence[i];
    while (begin <= end) {
      unsigned middle = (begin + end) / 2;
      sequence[middle] < x ? begin = middle + 1 : end = middle - 1;
    }
    for (; j >= begin; j--) {
      sequence.swap(j, j + 1);
    }
    sequence[begin] = x;
    std::cout << "i=" << i << "    " << sequence << "\n";
  }
}

template <class Key>
void show_selection_sort(staticSequence<Key>& sequence, const unsigned size) {
  for (unsigned i = 0; i < size - 1;) {
    unsigned min = i;
    for (int j = i + 1; j < size; j++) {
      if (sequence[min] > sequence[j]) min = j;
    }
    sequence.swap(i, min);
    std::cout << "i=" << ++i << "    " << sequence << "\n";
  }
}

template <class Key>
void show_bubble_sort(staticSequence<Key>& sequence, const unsigned size) {
  for (unsigned i = 1; i < size; i++) {
    for (unsigned j = size - 1; j >= i; j--) {
      if (sequence[j - 1] > sequence[j]) sequence.swap(j - 1, j);
    }
    std::cout << "i=" << i << "    " << sequence << "\n";
  }
}

template <class Key>
void show_shake_sort(staticSequence<Key>& sequence, const unsigned size) {
  unsigned i = 1, begin = 1, end = size - 1, sorted = 0;
  while (begin < end) {
    for (unsigned j = end; j >= begin; j--) {
      if (sequence[j - 1] > sequence[j]) {
        sequence.swap(j - 1, j);
        sorted = j;
      }
    }
    begin = sorted + 1;
    for (unsigned j = begin; j <= end; j++) {
      if (sequence[j - 1] > sequence[j]) {
        sequence.swap(j - 1, j);
        sorted = j;
      }
    }
    end = sorted - 1;
    std::cout << "i=" << i++ << "    " << sequence << "\n";
  }
}

/* LOGARITHMIC SORTING ALGORITHMS */

template <class Key>
void show_max_heap(int i, staticSequence<Key>& sequence, const unsigned size) {
  while (2 * i <= size) {
    unsigned max, child1 = 2 * i, child2 = child1 + 1;
    if (child2 >= size || sequence[child1] > sequence[child2])
      max = child1;
    else
      max = child2;
    if (sequence[max] <= sequence[i])
      break;
    else {
      sequence.swap(i, max);
      i = max;
    }
  }
}

template <class Key>
void show_heap_sort(staticSequence<Key>& sequence, const unsigned size) {
  unsigned it = 1;
  for (int i = size / 2; i >= 0; i--) {
    show_max_heap(i, sequence, size);
    std::cout << "i=" << it++ << "    " << sequence << "\n";
  }
  for (int i = size - 1; i > 1; i--) {
    sequence.swap(0, i);
    show_max_heap(0, sequence, i - 1);
    std::cout << "i=" << it++ << "    " << sequence << "\n";
  }
}

template <class Key>
void show_qsort(staticSequence<Key>& sequence, unsigned begin, unsigned end,
                unsigned& i) {
  if (begin >= end) return;
  unsigned b = begin, e = end;
  Key x = sequence[(b + e) / 2];
  while (b <= e) {
    while (sequence[b] < x) b++;
    while (x < sequence[e]) e--;
    if (b <= e) {
      sequence.swap(b, e);
      b++;
      if (e > 0) e--;
    }
  }
  std::cout << "i=" << i++ << ": " << sequence << "\n";
  if (begin < e) show_qsort(sequence, begin, e, i);
  if (b < end) show_qsort(sequence, b, end, i);
}

template <class Key>
void show_quick_sort(staticSequence<Key>& sequence, const unsigned size) {
  unsigned i = 1;
  show_qsort(sequence, 0, size - 1, i);
}

template <class Key>
void show_msort(staticSequence<Key>& sequence, unsigned begin, unsigned middle,
                unsigned end, unsigned& it) {
  staticSequence<Key> aux(end - begin + 1);
  unsigned i = begin, j = middle + 1, k = 0;
  while (i <= middle && j <= end) {
    if (sequence[i] < sequence[j])
      aux[k++] = sequence[i++];
    else
      aux[k++] = sequence[j++];
  }
  while (i <= middle) aux[k++] = sequence[i++];
  while (j <= end) aux[k++] = sequence[j++];
  for (unsigned i = 0; i < aux.size(); i++) sequence[begin + i] = aux[i];
  std::cout << "i=" << it++ << ": " << sequence << "\n";
}

template <class Key>
void show_msort_recursive(staticSequence<Key>& sequence, unsigned begin,
                          unsigned end, unsigned& i) {
  if (begin >= end) return;
  unsigned middle = (begin + end) / 2;
  show_msort_recursive(sequence, begin, middle, i);
  show_msort_recursive(sequence, middle + 1, end, i);
  show_msort(sequence, begin, middle, end, i);
}

template <class Key>
void show_merge_sort(staticSequence<Key>& sequence, const unsigned size) {
  unsigned i = 1;
  show_msort_recursive(sequence, 0, size - 1, 1);
}

/* OTHER ALGORITHMS */

template <class Key>
void show_shell_sort(staticSequence<Key>& sequence, const unsigned size) {
  unsigned i = 1, delta = size;
  while (delta > 1) {
    delta = ((5 * delta) - 1) / 11;
    if (delta == 0) delta = 1;
    for (unsigned i = delta; i < size; i++) {
      Key x = sequence[i];
      unsigned j = i;
      while ((j >= delta) && (x < sequence[j - delta])) {
        sequence[j] = sequence[j - delta];
        j = j - delta;
      }
      sequence[j] = x;
    }
    std::cout << "i=" << i++ << ": " << sequence << "\n";
  }
}

template <class Key>
void show_radix_sort(staticSequence<Key>& sequence, const unsigned size) {}

#endif